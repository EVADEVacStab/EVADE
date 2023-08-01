from setuptools import setup
from pybind11.setup_helpers import Pybind11Extension

ext_modules = [
    Pybind11Extension(
        "evade",
        ["binding.cpp"]
    )
]

setup(name='evade', ext_modules=ext_modules)
