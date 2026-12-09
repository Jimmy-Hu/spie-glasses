###
#
# global:
#
if(POLICY CMP0167)
  cmake_policy(SET CMP0167 NEW)
endif()

find_package (
  Boost
  REQUIRED
  )
###
#
# target: chat_server
#
set(CHAT_SERVER_SRCS
  "chat_server.cpp"
  "chat_message.hpp"
)
add_executable(chat_server ${CHAT_SERVER_SRCS})
set_target_properties(
  chat_server
  PROPERTIES
  OUTPUT_NAME "chat_server"
  RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin"
  C_STANDARD              90
  C_STANDARD_REQUIRED     ON
  CXX_STANDARD            17
  CXX_STANDARD_REQUIRED   ON
  )
if(TARGET Boost::headers)
  target_link_libraries(chat_server PRIVATE Boost::headers)
else()
  target_include_directories(chat_server PRIVATE ${Boost_INCLUDE_DIRS})
endif()
if(WIN32)
  target_link_libraries(chat_server PRIVATE wsock32 ws2_32) # as boost.asio dependency
endif()

###
#
# chat_client
#
set(CHAT_CLIENT_SRCS
  "chat_client.cpp"
  "chat_message.hpp"
)
add_executable(chat_client ${CHAT_CLIENT_SRCS})
set_target_properties(
  chat_client
  PROPERTIES
  OUTPUT_NAME "chat_client"
  RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin"
  C_STANDARD              90
  C_STANDARD_REQUIRED     ON
  CXX_STANDARD            17
  CXX_STANDARD_REQUIRED   ON
  )
if(TARGET Boost::headers)
  target_link_libraries(chat_client PRIVATE Boost::headers)
else()
  target_include_directories(chat_client PRIVATE ${Boost_INCLUDE_DIRS})
endif()
if(WIN32)
  target_link_libraries(chat_client PRIVATE wsock32 ws2_32) # as boost.asio dependency
endif()
