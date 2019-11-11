## EVADE

A c++-11 library to efficiently obtain constraints from vacuum stability in BSM
models with many scalar fields. The documentation for the library is available
at [jonaswittbrodt.gitlab.io/EVADE][doc].

### Usage

#### Compilation

The code compiles using cmake. If you cloned the repository and want to get
straight to using the code simply run

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=RELEASE ..
make -j
```

Setting the build type to `RELEASE` will turn on optimization and output the
binaries in the `bin` and the libraries in the `lib` subdirectory.

#### Dependencies

EVADE **requires** the homotopy solver [HOM4PS2]. If it is not already installed
(and its location specifies by the HOM4PS2_EXECUTABLE cmake variable) it will be
automatically downloaded.

An _optional_ alternative homotopy solver is [Bertini]. If it is installed the
executable will be automatically discovered by cmake and the corresponding code
will be compiled. The BERTINI_EXECUTABLE cmake variable can be used to manually
specify a non-standard location.

The EVADE binaries **require** the Config++ library. This can be installed
through the package manager on most linux distributions.

To generate documentation, EVADE uses Doxygen. If this _optional_ dependency is
available you can use the `make doc` target to generate html documentation. This is the same as the documentation available [online][doc].

Some models (currently only the MSSM) support getting their model parameters
from a [SLHALib] data array. To use this _optional_ interface the SLHALib header
`SLHADefs.h` needs to be available during compilation of EVADE. See e.g.
EVADE::Models::MSSM::ParametersFromSLHA.

#### Testing

EVADE includes a unit test suite that can be run with ctest.

#### Running

The provided executables accept configuration files as input and read parameters
from tabular files. As an example

```bash
./EVADE_MSSM example.cfg
```

Runs EVADE in the MSSM using default settings and a set of example parameter
points and saves the results to `testout.tsv`.

#### Linking

To link external code to the library you need to link the `lib/libEVADE` library and include the corresponding headers. When using cmake a simple
```
find_package(EVADE)
#...
target_link_libraries(yourTarget PRIVATE EVADE:EVADE)
```
should do the job.

A good place to start using EVADE is the `EVADE/EVADE.hpp` header file which
includes the recommended set of headers and provides convenience functions.

### Adding Models

The code for the models is generated using Mathematica and the corresponding
scripts in the `tools/Mathematica` directory, e.g. for the MSSM:

```Mathematica
<< GenerateModel.m
<< MSSM.m
generateMSSM[]
```

The content of the `Model.m` file defines all necessary input to generate a new
model. Only the scalar potential, the electroweak vacuum as well as variable and
field names are required.

<!-- Links -->

[hom4ps2]: http://www.math.nsysu.edu.tw/~leetsung/works/HOM4PS_soft_files/HOM4PS_Linux.htm

[bertini]: https://bertini.nd.edu/

[slhalib]: http://www.feynarts.de/slha/

[doc]: https://jonaswittbrodt.gitlab.io/EVADE
