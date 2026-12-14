add_mim_plugin(normtest
    BOOTSTRAP
    SOURCES
        normtest.cpp
        normalizers.cpp
)

if(TARGET mim-normtest-test)
    target_include_directories(mim-normtest-test PRIVATE "${CMAKE_BINARY_DIR}/include")
    add_dependencies(mim-normtest-test mim_normtest)
endif()
