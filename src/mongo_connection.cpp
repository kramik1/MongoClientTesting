#include "mongo_connection.h"

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/pool.hpp>

using namespace connection::mongodb;

mongocxx::instance instance{};

MongoConnection::MongoConnection(const std::string &host, int port) :
     uri("mongodb://" + host + ":" + std::to_string(port))
{}

mongocxx::client MongoConnection::getClient() const {
     return mongocxx::pool{uri};
}
