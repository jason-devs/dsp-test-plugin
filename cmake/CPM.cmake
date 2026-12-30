# CPM.cmake

set(CPM_VERSION 0.40.2)

set(CPM_DOWNLOAD_LOCATION
    "${CMAKE_BINARY_DIR}/cmake/CPM_${CPM_VERSION}.cmake"
)

if(NOT EXISTS "${CPM_DOWNLOAD_LOCATION}")
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/cmake")

    file(
        DOWNLOAD
        "https://github.com/cpm-cmake/CPM.cmake/releases/download/v${CPM_VERSION}/CPM.cmake"
        "${CPM_DOWNLOAD_LOCATION}"
        TLS_VERIFY ON
        STATUS CPM_DOWNLOAD_STATUS
    )

    list(GET CPM_DOWNLOAD_STATUS 0 CPM_DOWNLOAD_RESULT)

    if(NOT CPM_DOWNLOAD_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to download CPM.cmake")
    endif()
endif()

include("${CPM_DOWNLOAD_LOCATION}")
