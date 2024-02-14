set -e
cd "${0%/*}"
TF_CFLAGS=( $(python -c 'import tensorflow as tf; print(" ".join(tf.sysconfig.get_compile_flags()))') )
TF_LFLAGS=( $(python -c 'import tensorflow as tf; print(" ".join(tf.sysconfig.get_link_flags()))') )
TF_LFLAGS+=(-l:libtensorflow_cc.so.2)
g++ -g -shared -o evade/nn/_evadeOps.so cc/evadeOps.cc -fPIC ${TF_CFLAGS[@]} ${TF_LFLAGS[@]} -Wno-deprecated-declarations
pip install .