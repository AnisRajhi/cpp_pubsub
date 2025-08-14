// -------------------- HEADER INCLUDES --------------------

// Standard C++ library headers
#include <chrono>        // For time durations like milliseconds
#include <string>        // For std::string
#include <functional>    // For std::bind to connect callbacks
#include <memory>        // For std::shared_ptr smart pointers

// ROS 2 specific headers
#include "rclcpp/rclcpp.hpp"       // ROS 2 core C++ API (Node, Publisher, Timer, logging, etc.)
#include "std_msgs/msg/string.hpp" // Standard message type: String

// -------------------- USING DIRECTIVES --------------------

// Enables chrono literals like 500ms instead of std::chrono::milliseconds(500)
using namespace std::chrono_literals;


// -------------------- CLASS DEFINITION --------------------

// Our node inherits from rclcpp::Node to gain ROS node capabilities
class MinimalPublisher : public rclcpp::Node {

public:
    // ----------- CONSTRUCTOR -----------
    MinimalPublisher()
    : Node("minimal_publisher"), // Call base Node constructor, giving our node the name "minimal_publisher"
      count_(0)                   // Initialize message counter to zero
    {
        // Create a publisher for String messages on the topic "topic"
        // Queue size is 10 messages (if subscriber is slow, old messages get dropped after 10)
        publisher_ = this->create_publisher<std_msgs::msg::String>("topic", 10);

        // Create a wall timer that fires every 500 milliseconds
        // The callback function is bound to this instance (&MinimalPublisher::timer_callback, this)
        // The timer object is stored in a shared_ptr so ROS 2 can manage its lifetime
        timer_ = this->create_wall_timer(
            500ms,  // duration between calls
            std::bind(&MinimalPublisher::timer_callback, this) // member function bound to this object
        );
    }

private:
    // ----------- TIMER CALLBACK FUNCTION -----------
    // This function runs each time the timer fires (every 500 ms)
    void timer_callback() {
        // Create a new String message
        auto message = std_msgs::msg::String();

        // Fill it with text + a counter value (increment counter each time)
        message.data = "Hello!! " + std::to_string(count_++);

        // Log the message to console
        // get_logger() is inherited from rclcpp::Node
        // message.data.c_str() converts std::string to a C-style string for printf-style formatting
        RCLCPP_INFO(this->get_logger(), "Publishing: '%s'", message.data.c_str());

        // Publish the message to the topic
        // publisher_ is a shared pointer, so we use -> to call publish()
        publisher_->publish(message);
    }

    // ----------- MEMBER VARIABLES -----------

    // Smart pointer to a timer object; ROS 2 manages this through shared ownership
    rclcpp::TimerBase::SharedPtr timer_;

    // Smart pointer to a publisher that publishes String messages
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;

    // Counter used to add unique numbers to each published message
    size_t count_;
};


// -------------------- MAIN FUNCTION --------------------

int main(int argc, char * argv[]) {
    // Initialize the ROS 2 system (parses arguments, sets up communications)
    rclcpp::init(argc, argv);

    // Spin the node:
    // - std::make_shared creates a shared_ptr to our MinimalPublisher object
    // - spin() processes incoming messages and timers until Ctrl+C is pressed
    rclcpp::spin(std::make_shared<MinimalPublisher>());

    // Clean shutdown: frees all ROS resources and stops communication
    rclcpp::shutdown();

    // Normal program termination
    return 0;
}