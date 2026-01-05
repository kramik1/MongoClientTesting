#ifndef TESTINGSTUFF_MONGO_QUERY_CPP_H
#define TESTINGSTUFF_MONGO_QUERY_CPP_H

#include "mongo_query.h"

#include <iostream>
#include <thread>
#include <boost/asio.hpp>
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>

#include <mongocxx/exception/exception.hpp>


using namespace query::mongo;

void run_query(boost::asio::io_context& io_context, const std::string& query_name) {
    boost::asio::post(io_context, [query_name] {
        try {
            std::cout << "Executing query: " << query_name << " on thread " << std::this_thread::get_id() << std::endl;

            auto db = client["testdb"];
            auto coll = db["testcollection"];

            auto result = coll.find_one({});
            if (result) {
                std::cout << "Found a document for query: " << query_name << std::endl;
            } else {
                std::cout << "No documents found for query: " << query_name << std::endl;
            }
        } catch (const mongocxx::exception& e) {
            std::cerr << "MongoDB Exception for query " << query_name << ": " << e.what() << std::endl;
        }
    });
}


#endif //TESTINGSTUFF_MONGO_QUERY_CPP_H