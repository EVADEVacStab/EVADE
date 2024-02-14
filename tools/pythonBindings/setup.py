from setuptools import setup, find_packages
from pybind11.setup_helpers import intree_extensions
import re

ext_modules = intree_extensions(
        ["evade/_modelBindings.cpp"],
    )
# auto generate easy access to model bindings
with open('evade/_modelBindings.cpp', 'r') as file:
    data = file.read()

# find all occurences of CREATE_BINDING(...)
matches = re.findall(r'CREATE_BINDING\((.*?)\)', data)
matches.remove('MODEL')

with open('evade/models.py', 'w') as file:
    file.write('from . import _modelBindings\n')
    for match in matches:
        file.write(f'{match} = _modelBindings.{match}\n')

# also generate the nn model bindings
def bindingString(name):
    snakeName = re.sub('(.)([A-Z][a-z]+)', r'\1_\2', name)
    snakeName = re.sub('([a-z0-9])([A-Z])', r'\1_\2', snakeName).lower()
    return f"""

#############################################
# start of {name}
#############################################

@_ops.RegisterGradient("{name}Loss")
def _{snakeName}_grad(op, grad, *_):
    # field grad is implemented in c++
    fieldGrad = _opsModule.{snakeName}_loss_grad(op.inputs[0], op.inputs[1], op.inputs[2], op.inputs[3], op.inputs[4], op.outputs[0], op.outputs[1], op.outputs[2], op.inputs[5])
    # mutiply grads with grad for each rho
    fieldGrad = _tf.reduce_sum(_tf.multiply(grad[...,_tf.newaxis], fieldGrad), axis=1)
    return None, fieldGrad, None, None, None, None

@_ops.RegisterGradient("{name}Potential")
def _{snakeName}_pot_grad(op, grad, *_):
    # field grad is implemented in c++
    fieldGrad = _opsModule.{snakeName}_potential_grad(op.inputs[0], op.inputs[1], op.inputs[2])
    # mutiply grads with grad for each rho
    fieldGrad = _tf.multiply(grad[...,_tf.newaxis], fieldGrad)
    return fieldGrad, None, None

class {name}():
    @staticmethod
    def loss(rho, phi, params, indices, falseVacuum, mode = 0):
        \"""
        Calculates the loss for the path given by rho and phi. 
        Use indices to specify which of the fields are given in phi.
        False vacuum is used in the boundary condition at rho = rho[-1] only.
        Optionally the loss can be computed for only the boundary or the equation.

        Args:
            rho: The path parameter, this should be the batch of model inputs.
            phi: The field values along the path. This should be the output of the model, i.e. a rank 2 Tensor with predicted fields for each rho.
            params: The parameters of the potential.
            indices: The indiced in the list of all fields for the fields given in phi.
            falseVacuum: The EWV vacuum.
            mode: 0 for full loss, 1 for boundary only, 2 for equation only

        Returns:
            The loss computed at each Rho.
        \"""
        return _tf.reduce_sum(_opsModule.{snakeName}_loss(rho, phi, params, indices, falseVacuum, mode)[0], axis=1)
    
    @staticmethod
    def potential(phi, params, indices):
        return _opsModule.{snakeName}_potential(phi, params, indices)
    
#############################################
# end of {name}
#############################################

    """

def header():
    return """
import tensorflow as _tf
from tensorflow.python.framework import ops as _ops
from tensorflow.python.platform import resource_loader as _resource_loader
_opsModule = _tf.load_op_library(_resource_loader.get_path_to_datafile('_evadeOps.so'))
    """

with open('cc/evadeOps.cc', 'r') as file:
    data = file.read()

# find all occurences of REGISTER(...)
matches = re.findall(r'REGISTER\((.*?)\)', data)
matches.remove('MODEL')
matches.remove('MODEL')

with open('evade/nn/models.py', 'w') as file:
    file.write(header())
    for match in matches:
        file.write(bindingString(match))

setup(
    name='evade',
    version="1.0",
    ext_modules=ext_modules,
    packages=find_packages(),
    include_package_data=True,
)


