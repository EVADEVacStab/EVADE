get_filename_component(HOM4PS2dir ${HOM4PS2} DIRECTORY)
ExternalProject_Add(
	hom4ps2

	URL http://www.math.nsysu.edu.tw/~leetsung/works/HOM4PS_soft_files/HOM4PS2_64-bit.tar.gz
	URL_MD5 134a2539faf2c0596eaf039e7ccc1677

	SOURCE_DIR ${HOM4PS2dir}
	CMAKE_COMMAND true
	BUILD_COMMAND true
	INSTALL_COMMAND true
)
