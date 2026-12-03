#include <boost/version.hpp>
#if BOOST_VERSION >= 108800
#include <boost/process/v1.hpp>
#else
#include <boost/process.hpp>
#endif
#include <vector>
#include <boost/asio.hpp>
#include <boost/system/error_code.hpp>
#include <iostream>
#include <fmt/format.h>

int main() {
#if BOOST_VERSION >= 108800
    namespace bp = boost::process::v1;
#else
    namespace bp = boost::process;
#endif
    boost::asio::io_context ios;
    std::vector<char> buf;

    bp::async_pipe ap(ios,stdin);

    // ap < stdin;
    // ap > stdout;

    // bp::child c(bp::search_path("cmake"), "--help", bp::std_out > ap, bp::std_out > stdout);

    auto f = [&ap](const boost::system::error_code &ec, std::size_t size)
        {
            fmt::print(
                "error: {}\n"
                "size : {}\n",
                std::system_category().message(ec.value()),
                size);
        };
    boost::asio::async_read(ap, boost::asio::buffer(buf),f);
    ios.run();
    c.wait();
    int result = c.exit_code();
}
