# Locate the user-installed MPFR and GMP shared libraries for the opt-in FP256 build.
# Defines the imported target mosaiq::mpfr.

find_path(MOSAIQ_MPFR_INCLUDE_DIR mpfr.h HINTS /usr/local/include /opt/homebrew/include)
find_path(MOSAIQ_GMP_INCLUDE_DIR gmp.h HINTS /usr/local/include /opt/homebrew/include)
find_library(MOSAIQ_MPFR_LIBRARY NAMES mpfr HINTS /usr/local/lib /opt/homebrew/lib)
find_library(MOSAIQ_GMP_LIBRARY NAMES gmp HINTS /usr/local/lib /opt/homebrew/lib)

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(MosaiqMpfr
    REQUIRED_VARS MOSAIQ_MPFR_INCLUDE_DIR MOSAIQ_GMP_INCLUDE_DIR MOSAIQ_MPFR_LIBRARY MOSAIQ_GMP_LIBRARY)

file(STRINGS "${MOSAIQ_MPFR_INCLUDE_DIR}/mpfr.h" _mosaiq_mpfr_ver REGEX "^#define MPFR_VERSION_STRING ")
string(REGEX REPLACE ".*\"(.*)\".*" "\\1" MOSAIQ_MPFR_VERSION "${_mosaiq_mpfr_ver}")
if(NOT MOSAIQ_MPFR_VERSION STREQUAL "4.2.2")
    message(FATAL_ERROR "MOSAIQ_LINDHARD_BUILD_FP256 requires MPFR 4.2.2, found ${MOSAIQ_MPFR_VERSION}")
endif()

set(_mosaiq_gmp_parts "")
foreach(_p __GNU_MP_VERSION __GNU_MP_VERSION_MINOR __GNU_MP_VERSION_PATCHLEVEL)
    file(STRINGS "${MOSAIQ_GMP_INCLUDE_DIR}/gmp.h" _line REGEX "^#define ${_p}[ \t]+[0-9]+")
    string(REGEX REPLACE ".*[ \t]([0-9]+).*" "\\1" _n "${_line}")
    list(APPEND _mosaiq_gmp_parts "${_n}")
endforeach()
list(JOIN _mosaiq_gmp_parts "." MOSAIQ_GMP_VERSION)
if(NOT MOSAIQ_GMP_VERSION STREQUAL "6.3.0")
    message(FATAL_ERROR "MOSAIQ_LINDHARD_BUILD_FP256 requires GMP 6.3.0, found ${MOSAIQ_GMP_VERSION}")
endif()

foreach(_lib IN ITEMS "${MOSAIQ_MPFR_LIBRARY}" "${MOSAIQ_GMP_LIBRARY}")
    if(_lib MATCHES "\\.a$")
        message(FATAL_ERROR "MOSAIQ_LINDHARD_BUILD_FP256 links MPFR and GMP dynamically; found ${_lib}")
    endif()
endforeach()

if(NOT TARGET mosaiq::mpfr)
    add_library(mosaiq::mpfr INTERFACE IMPORTED)
    set_target_properties(mosaiq::mpfr PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${MOSAIQ_MPFR_INCLUDE_DIR};${MOSAIQ_GMP_INCLUDE_DIR}"
        INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${MOSAIQ_MPFR_INCLUDE_DIR};${MOSAIQ_GMP_INCLUDE_DIR}"
        INTERFACE_LINK_LIBRARIES "${MOSAIQ_MPFR_LIBRARY};${MOSAIQ_GMP_LIBRARY}")
endif()

mark_as_advanced(MOSAIQ_MPFR_INCLUDE_DIR MOSAIQ_GMP_INCLUDE_DIR MOSAIQ_MPFR_LIBRARY MOSAIQ_GMP_LIBRARY)
