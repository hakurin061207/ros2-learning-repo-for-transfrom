#include "geometry_msgs/msg/transform_stamped.hpp"//提供消息接口
#include "rclcpp/rclcpp.hpp"
#include "tf2/LinearMath/Quaternion.h"//提供四元数的相关头文件
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"//消息类型转换函数
#include "tf2_ros/transform_broadcaster.h"//坐标广播器类
#include "chrono"
using namespace std::chrono_literals;
class TFBroadcaster: public rclcpp::Node
{
    private: 
        std::shared_ptr<tf2_ros::TransformBroadcaster> broadcaster_;
        rclcpp::TimerBase::SharedPtr timer_;
        public:
        TFBroadcaster(const std::string& name):Node(name)
        {
            broadcaster_=std::make_shared<tf2_ros::TransformBroadcaster>(this);//这里传入当前节点指针，表示：这个广播器依附于当前 ROS2 节点工作。
            timer_=this->create_wall_timer(100ms,std::bind(&TFBroadcaster::publish_tf,this));
        }
        void publish_tf()
        {
            geometry_msgs::msg::TransformStamped transform;
            transform.header.stamp = this->get_clock()->now();
            transform.header.frame_id = "map";
            transform.child_frame_id = "base_link";
            transform.transform.translation.x = 2.0;
            transform.transform.translation.y = 3.0;
            transform.transform.translation.z = 0.0;
            // 1. 声明四元数对象
            tf2::Quaternion q;  // tf2命名空间下的四元数类

            // 2. 通过欧拉角设置四元数
            q.setRPY(0.0, 0.0, 30 * M_PI / 180.0);//让你填入欧拉角，这个函数转换为四元数
            //       roll  pitch yaw (弧度制)
            //       绕X轴  绕Y轴  绕Z轴

            // 3. 转换为ROS消息格式
            transform.transform.rotation = tf2::toMsg(q);
            // transform: 某个变换对象
            //   .transform: 变换的几何信息部分
            //     .rotation: 旋转分量（geometry_msgs::Quaternion类型）
            // tf2::toMsg(): 将tf2::Quaternion转换为geometry_msgs::Quaternion
            this->broadcaster_->sendTransform(transform);
        }
};


int main(int argc, char** argv)
{
 rclcpp::init(argc, argv);
 auto node = std::make_shared<TFBroadcaster>("broadcaster");
 rclcpp::spin(node);
 rclcpp::shutdown();
 return 0;
}