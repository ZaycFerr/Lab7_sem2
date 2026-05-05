cmake_minimum_required(VERSION 3.20)
project(Lab7_Multithreading)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Добавляем флаг для поддержки потоков
find_package(Threads REQUIRED)

# Вариант с async/future
add_executable(Lab7_Async variant4_async.cpp)
target_link_libraries(Lab7_Async Threads::Threads)

# Вариант с thread
add_executable(Lab7_Thread variant4_thread.cpp)
target_link_libraries(Lab7_Thread Threads::Threads)

# Если хотите основную цель с именем Lab7_Multithreading (выберите один из вариантов)
# Вариант А: сделать async основным
add_executable(Lab7_Multithreading variant4_async.cpp)
target_link_libraries(Lab7_Multithreading Threads::Threads)

# Или вариант Б: сделать thread основным (раскомментируйте нужный)
# add_executable(Lab7_Multithreading variant4_thread.cpp)
# target_link_libraries(Lab7_Multithreading Threads::Threads)