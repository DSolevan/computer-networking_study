add_executable(server6 server.cpp)
add_executable(client6 client.cpp)

target_link_libraries(server6 ws2_32)
target_link_libraries(client6 ws2_32)
