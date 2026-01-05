#ifndef TESTINGSTUFF_MONGO_CONNECTION_H
#define TESTINGSTUFF_MONGO_CONNECTION_H

#include <string>
#include <mongocxx/client.hpp>
#include <mongocxx/uri.hpp>

namespace connection::mongodb {

    class MongoConnection {
    public:
        /**
         * Define the host and port; this connection should be application wide
         */
        MongoConnection(const std::string& host, int port);

        /**
         * Get a client connection from the pool
         */
        [[nodiscard]] mongocxx::client getClient() const;

    private:
        mongocxx::uri uri;
    };

}

#endif //TESTINGSTUFF_MONGO_CONNECTION_H