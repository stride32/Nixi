#include <app/application.hpp>

#include <boost/asio.hpp>

int main(int argc, char **argv) {
    boost::asio::io_context context;
    
    Nixi::Application* application = new Nixi::Application();
    
    boost::asio::co_spawn(context, application->run(), boost::asio::detached);

    context.run();
}
