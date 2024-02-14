set -e
cd "${0%/*}"
TF_CFLAGS=( $(python -c 'import tensorflow as tf; print(" ".join(tf.sysconfig.get_compile_flags()))') )
TF_LFLAGS=( $(python -c 'import tensorflow as tf; print(" ".join(tf.sysconfig.get_link_flags()))') )
TF_LFLAGS+=(-l:libtensorflow_cc.so.2)
nvcc -c -o cc/cudaKernels.cu.o cc/cudaKernels.cu.cc ${TF_CFLAGS[@]} -D GOOGLE_CUDA=1 -x cu -Xcompiler -fPIC --expt-relaxed-constexpr
g++ -shared -o evade/nn/_evadeOps.so cc/evadeOps.cc cc/cudaKernels.cu.o -fPIC ${TF_CFLAGS[@]} ${TF_LFLAGS[@]} -D SHOULD_REGISTER_GPU=1 -Wno-deprecated-declarations
pip install .