#include "image_sink.hpp"
#include "server.hpp"
#include "session.hpp"
#include "session_manager.hpp"
// internal api
// external api
#include <boost/asio.hpp>
#include <boost/system/error_code.hpp>
#include <msgpack.hpp>
#include <nlohmann/json.hpp>
// standard api
#include <cstdlib>
#include <deque>
#include <iostream>
#include <list>
#include <memory>
#include <set>
#include <map>
#include <utility>
#include <thread>
#include <algorithm>



int main(int argc, char* argv[])
{    try
    {
        if (argc < 2)
        {
            std::cerr << "Usage: server <port>\n";
            return 1;
        }

        boost::asio::io_context io_context;
        boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::tcp::v4(), std::atoi(argv[1]));
        server s(io_context,endpoint);
        std::thread t([&]() { io_context.run();});
        image_sink().open();
        std::string str;
        api::command_parser cp;
        bool continued = false;
        while (true) {
            if (!std::getline(std::cin,str))
                break;
            if (str == "exit") {
                std::cerr << "[info] exit server" << std::endl;
                s.close();
                break;
            }
            cp.parse(str.begin(),str.end());
            if (cp.is_complete()) {
                auto v = cp.get();
                s.write(std::move(v));
                cp.clear();
                continued = false;
            }
            else {
                continued = true;
            }
        }
        t.join();
        image_sink().close();
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << "\n";
    }
    return 0;
}

