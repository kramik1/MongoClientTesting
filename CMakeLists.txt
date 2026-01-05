cmake_minimum_required(VERSION 4.0.2)
project(TestingStuff VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# TODO would like to add this via vcpkg but the Rocky9 OS does not have the minium required autotools
include_directories(qt6)

find_package(Boost 1.88.0 COMPONENTS asio REQUIRED)
find_package(MongoCXX 4.0.0 COMPONENTS mongo-cxx-driver CONFIG REQUIRED)

add_executable(TestingStuff src/test_mongo.cpp
        src/mongo_query.cpp
        src/mongo_query.h
        src/mongo_connection.cpp
        src/mongo_connection.h
        src/MongoQuery.cpp
        src/MongoQuery.h)

if (Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS})
    target_link_libraries(TestingStuff PRIVATE Boost::boost)
endif ()

if (MongoCXX_FOUND)
    target_include_directories(TestingStuff PRIVATE
            ${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include/mongocxx/v_noabi
            ${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/include/bsoncxx/v_noabi
    )
    # nclude_directories(${MongoCXX_INCLUDE_DIRS})
    target_link_libraries(TestingStuff PRIVATE ${MongoCXX_LIBRARIES})
endif ()
