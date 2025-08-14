// -------------------- HEADER INCLUDES --------------------

// Standard C++ library headers
#include <memory>        // For std::shared_ptr smart pointers

// ROS 2 specific headers
#include "rclcpp/rclcpp.hpp"       // ROS 2 core C++ API (Node, Subscriber, logging, etc.)
#include "std_msgs/msg/string.hpp" // Standard message type: String


// -------------------- CLASS DEFINITION --------------------

// Our node inherits from rclcpp::Node so it can use all ROS node features
class MinimalSubscriber : public rclcpp::Node {

public:
    // ----------- CONSTRUCTOR -----------
    MinimalSubscriber()
    : Node("minimal_subscriber") // Give our node the name "minimal_subscriber"
    {
        // Create a subscription for String messages on the topic "topic"
        // Queue size = 10 messages (messages in excess will be dropped if not processed)
        // The second argument is the callback function that handles incoming messages.
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "topic",                     // Topic name (must match publisher's topic)
            10,                          // Queue size
            std::bind(                   // Bind member function callback
                &MinimalSubscriber::topic_callback, // Which function to call
                this,                     // Pointer to this instance
                std::placeholders::_1     // Placeholder for the message parameter
            )
        );
    }

private:
    // ----------- SUBSCRIPTION CALLBACK FUNCTION -----------
    // Runs whenever a message arrives on the subscribed topic
    void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
        // msg is a shared pointer to the received message
        // ROS 2 gives it as a shared_ptr so no copies are made, just reference-counted access
        // c_str() is needed because RCLCPP_INFO uses C-style format strings
        RCLCPP_INFO(this->get_logger(), "I heard: '%s'", msg->data.c_str());
    }

    // ----------- MEMBER VARIABLES -----------

    // Smart pointer to a subscription object; ROS 2 manages this through shared ownership
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};


// -------------------- MAIN FUNCTION --------------------

int main(int argc, char * argv[]) {
    // Initialize the ROS 2 system (sets up middleware, parses arguments)
    rclcpp::init(argc, argv);

    // Spin the node:
    // - std::make_shared creates a shared_ptr to our MinimalSubscriber object
    // - spin() keeps the node alive and processing callbacks until Ctrl+C
    rclcpp::spin(std::make_shared<MinimalSubscriber>());

    // Clean shutdown of ROS 2
    rclcpp::shutdown();

    // Normal program termination
    return 0;
}
