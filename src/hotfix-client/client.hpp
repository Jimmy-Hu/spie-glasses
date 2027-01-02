#ifndef API_SRC_IMAGE_CLIENT_CLIENT_HPP_INCLUDED
#define API_SRC_IMAGE_CLIENT_CLIENT_HPP_INCLUDED

// internal api
#include <api/asio_msgpack.hpp>
#include <api/message_io_object.hpp>
#include <api/msgpack_reader.hpp>
#include <api/msgpack_writer.hpp>
#include <api/cv_msgpack.hpp>
#include <api/image_sink.hpp>
#include <api/requester.hpp>
#include <api/responser.hpp>
#include <api/dispatcher.hpp>
#include <api/parser.hpp>
#include <api/pointer_compare.hpp>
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

using boost::asio::ip::tcp;
using json = nlohmann::json ;

class client
{
public:
    using command_type = std::vector<std::string>;
    client(boost::asio::io_context& io_context,
                tcp::resolver::results_type endpoint_iterator)
        : m_ios(io_context)
        , m_socket(io_context)
        , m_w(m_socket)
        , m_work(boost::asio::make_work_guard(io_context))
        , m_msgio(m_socket)
    {
        do_connect(endpoint_iterator);
        m_msgio.set_error_handler([this](auto const & ec){this->do_exit();});
    }

    void close() {
       boost::asio::post(m_ios.get_executor(), [this]() {m_socket.close();});
    }
private:
    void on_connected() {
        m_msgio.async_dispatch();
        m_msgio.post("asdf",std::vector<std::string>{"hello", "world"});
        m_msgio.post("asdf",std::vector<std::string>{"hello", "world"});
        m_msgio.post("asdf",std::vector<std::string>{"hello", "world"});
    }
    void do_write() {
        auto sbuf = std::make_shared<msgpack::sbuffer>();
        std::vector<std::string> v {"hello","world"};
        msgpack::pack(*sbuf, v);
        msgpack::pack(*sbuf, v);
        m_w.async_write(*sbuf,[sbuf](auto && ec) { std::cerr << "write done" << std::endl; });
    }
    void do_connect(tcp::resolver::results_type endpoint_iterator)
        {
            boost::asio::async_connect(
                m_socket, endpoint_iterator,
                [this](boost::system::error_code const & ec, boost::asio::ip::tcp::endpoint)
                {
                    if (!ec) {
                        this->on_connected();
                    }
                    else {
                        this->do_exit();
                    }
                });
        }
    void do_exit() {
        m_socket.close();
    }
private:
    boost::asio::io_context& m_ios;
    boost::asio::executor_work_guard<boost::asio::io_context::executor_type> m_work;
    tcp::socket m_socket;
    api::msgpack_writer m_w;
    api::message_io_object m_msgio;
};

#endif // API_SRC_IMAGE_CLIENT_CLIENT_HPP_INCLUDED
