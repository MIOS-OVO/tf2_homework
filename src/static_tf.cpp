#include <memory>

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <rclcpp/rclcpp.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/static_transform_broadcaster.h>

class StaticTfNode : public rclcpp::Node
{
public:
  StaticTfNode()
  : Node("static_tf"), broadcaster_(this)
  {
    constexpr double kPi = 3.14159265358979323846;
    constexpr double kPitch = 10.0 * kPi / 180.0;

    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = now();
    transform.header.frame_id = "base_link";
    transform.child_frame_id = "laser";
    transform.transform.translation.x = 0.35;
    transform.transform.translation.y = 0.0;
    transform.transform.translation.z = 0.18;

    // x 向前、z 向上。绕 +y 转正角，雷达的前轴向下倾斜。
    tf2::Quaternion rotation;
    rotation.setRPY(0.0, kPitch, 0.0);
    transform.transform.rotation.x = rotation.x();
    transform.transform.rotation.y = rotation.y();
    transform.transform.rotation.z = rotation.z();
    transform.transform.rotation.w = rotation.w();

    broadcaster_.sendTransform(transform);
    RCLCPP_INFO(get_logger(), "Published static TF edge base_link -> laser");
  }

private:
  tf2_ros::StaticTransformBroadcaster broadcaster_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<StaticTfNode>());
  rclcpp::shutdown();
  return 0;
}
