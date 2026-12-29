#include "client.hpp"

int main(int argc, char* argv[])
{
    try
    {
        if (argc != 3)
        {
            std::cerr << "Usage: client <host> <port>\n";
            return 1;
        }

        boost::asio::io_context io_context;

        tcp::resolver resolver(io_context);
        auto endpoint_iterator = resolver.resolve(argv[1], argv[2]);
        client c(io_context, endpoint_iterator);

        std::thread t(
            [&io_context](){
                io_context.run();
                std::cerr << "[thread] ending" << std::endl;
            });
        // c.close();
        t.join();
    }
    catch (std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << "\n";
    }
    return 0;
}
