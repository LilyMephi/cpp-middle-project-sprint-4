
# Настраиваем библиотеки metric_accumulator_impl и metric_impl
add_subdirectory(metric_accumulator_impl)
add_subdirectory(metric_impl)

add_library(function
    function.cpp
)

add_library(file
    file.cpp
)

add_library(metric
    metric.cpp
    metric_impl/code_lines_count.cpp
    metric_impl/cyclomatic_complexity.cpp
    metric_impl/parameters_count.cpp
    metric_impl/naming_style.cpp
)

add_library(analyse analyse.cpp)

target_link_libraries(metric
    PRIVATE
        function
)

target_link_libraries(analyse
    PRIVATE
        metric
)

add_library(metric_accumulator
    metric_accumulator.cpp
    metric_accumulator_impl/average_accumulator.cpp
    metric_accumulator_impl/sum_average_accumulator.cpp
    metric_accumulator_impl/categorical_accumulator.cpp

)

target_link_libraries(metric_accumulator
    PUBLIC
        function
        file
)

add_library(cmd_options
    cmd_options.cpp
)

target_link_libraries(cmd_options
    PRIVATE
        ${Boost_LIBRARIES}
)
target_include_directories(cmd_options
    PUBLIC
        ${Boost_INCLUDE_DIRS}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)


