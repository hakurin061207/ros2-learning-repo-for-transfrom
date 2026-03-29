#include "geometry_msgs/msg/transform_stamped.hpp"//提供消息接口
#include "rclcpp/rclcpp.hpp"
#include "tf2/LinearMath/Quaternion.h"//提供四元数的相关头文件
#include "tf2_geometry_msgs/tf2_geometry_msgs.hpp"//消息类型转换函数
#include "tf2_ros/transform_listener.h"//坐标监听类
#include "chrono"
#include "tf2_ros/buffer.h"
#include "tf2/utils.h"//四元数转欧拉角
using namespace std::chrono_literals;
class TFBroadcaster: public rclcpp::Node
{
    private: 
        std::shared_ptr<tf2_ros::TransformListener> listener_;
        rclcpp::TimerBase::SharedPtr timer_;
        std::shared_ptr<tf2_ros::Buffer> buffer_;
        public:
        TFBroadcaster(const std::string& name):Node(name)
        {
            buffer_=std::make_shared<tf2_ros::Buffer>(this->get_clock());
            listener_=std::make_shared<tf2_ros::TransformListener>(*buffer_,this);//这里传入当前节点指针，表示：这个广播器依附于当前 ROS2 节点工作。
            timer_=this->create_wall_timer(1000ms,std::bind(&TFBroadcaster::get_transform,this));
            
        }
        void get_transform()
        {
            //从buffer_中查询坐标关系
            /*
            检测坐标关系是否发布,也可以用
            if(buffer_->canTransform("base_link","target_point",this->get_clock()->now()))
            {
                const auto transform = buffer_->lookupTransform(
                    "base_link","target_point",this->get_clock()->now(),rclcpp::Duration::from_seconds(1.0f)
                );
            }代替
            */
            try
            {
                const auto transform = buffer_->lookupTransform(
                    "base_link","target_point",this->get_clock()->now(),rclcpp::Duration::from_seconds(1.0f)
                );
                //获取查询结果
                auto translation = transform.transform.translation;//这里不用translation也可以，直接在下面用transform.transform.translation就可以
                auto rotation = transform.transform.rotation;
                double yaw_,pitch_,raw_;
                tf2::getEulerYPR(rotation,yaw_,pitch_,raw_);
                RCLCPP_INFO(this->get_logger(),"平移:%f,%f,%f",translation.x,translation.y,translation.z);
                RCLCPP_INFO(this->get_logger(),"旋转:%f,%f,%f",yaw_,pitch_,raw_);

            }
            catch(const std::exception& ex)
            {
                RCLCPP_WARN(this->get_logger(),"%s",ex.what());
            }
            
        }
};


int main(int argc, char** argv)
{
 rclcpp::init(argc, argv);
 auto node = std::make_shared<TFBroadcaster>("listener");
 rclcpp::spin(node);
 rclcpp::shutdown();
 return 0;
}
