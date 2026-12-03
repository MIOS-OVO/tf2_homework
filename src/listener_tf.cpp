#include <chrono>
#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <tf2/exceptions.h>
#include <tf2/time.h>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

class ListenerTfNode : public rclcpp::Node
{
public:
  ListenerTfNode()
  : Node("listener_tf"), buffer_(get_clock()), listener_(buffer_, this, false)
  {
    timer_ = create_wall_timer(std::chrono::seconds{1}, [this]() {log_transform();});
  }

private:
  void log_transform()
  {
    constexpr char kTargetFrame[] = "base_link";
    constexpr char kSourceFrame[] = "laser";

    try {
      // 将 laser 中的点换算到 base_link，API 参数按 target、source 排列。
      const auto result = buffer_.lookupTransform(
        kTargetFrame, kSourceFrame, tf2::TimePointZero, tf2::Duration::zero());
      const auto & translation = result.transform.translation;
      const auto & rotation = result.transform.rotation;

      RCLCPP_INFO(
        get_logger(),
        "target=%s source=%s | translation (m) = (%.3f, %.3f, %.3f) | "
        "rotation (x, y, z, w) = (%.5f, %.5f, %.5f, %.5f)",
        kTargetFrame, kSourceFrame, translation.x, translation.y, translation.z,
        rotation.x, rotation.y, rotation.z, rotation.w);
    } catch (const tf2::TransformException & error) {
      RCLCPP_WARN(
        get_logger(), "TF unavailable (target=%s source=%s): %s",
        kTargetFrame, kSourceFrame, error.what());
    }
  }

  tf2_ros::Buffer buffer_;
  tf2_ros::TransformListener listener_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ListenerTfNode>());
  rclcpp::shutdown();
  return 0;
}
