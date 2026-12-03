#include <memory>

#include <geometry_msgs/msg/transform_stamped.hpp>
#include <rclcpp/rclcpp.hpp>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
#include <turtlesim/msg/pose.hpp>

class DynamicTfNode : public rclcpp::Node
{
public:
  DynamicTfNode()
  : Node("dynamic_tf"), broadcaster_(this)
  {
    pose_sub_ = create_subscription<turtlesim::msg::Pose>(
      "/turtle1/pose", 10,
      [this](turtlesim::msg::Pose::ConstSharedPtr pose) {
        on_pose(*pose);
      });
  }

private:
  void on_pose(const turtlesim::msg::Pose & pose)
  {
    geometry_msgs::msg::TransformStamped transform;
    // Pose 没有 Header，收到消息后用当前节点时间给 TF 打时间戳。
    transform.header.stamp = now();
    transform.header.frame_id = "world";
    transform.child_frame_id = "turtle1";
    transform.transform.translation.x = pose.x;
    transform.transform.translation.y = pose.y;
    transform.transform.translation.z = 0.0;

    tf2::Quaternion rotation;
    rotation.setRPY(0.0, 0.0, pose.theta);
    transform.transform.rotation.x = rotation.x();
    transform.transform.rotation.y = rotation.y();
    transform.transform.rotation.z = rotation.z();
    transform.transform.rotation.w = rotation.w();

    broadcaster_.sendTransform(transform);
  }

  tf2_ros::TransformBroadcaster broadcaster_;
  rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr pose_sub_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<DynamicTfNode>());
  rclcpp::shutdown();
  return 0;
}
