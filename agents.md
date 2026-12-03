# TF 树作业的代理协作说明

## 项目概览

本包用三个 ROS 2 节点演示固定雷达的位姿、小乌龟的实时位姿和 TF 查询。以 ROS 2 Foxy、C++14、ament_cmake 为基准。

## 项目结构

- 修改依赖时同时核对 `package.xml` 和 `CMakeLists.txt`。在动态目标的依赖列表中保留 `turtlesim`。
- 新增可运行目标时沿用 `CMakeLists.txt` 的 `lib/${PROJECT_NAME}` 安装位置，供 `ros2 run` 查找。

## 功能入口

- 雷达安装位姿从 `src/static_tf.cpp` 的 `StaticTfNode` 构造函数改起。
- 乌龟位姿映射从 `src/dynamic_tf.cpp` 的 `on_pose` 改起。
- 查询与日志从 `src/listener_tf.cpp` 的 `log_transform` 改起。

## 环境基线

- 将本包放在 Ubuntu 20.04 的 Foxy 工作区 `src/` 下，在工作区根目录使用 colcon 构建。运行 GUI 验收时准备 turtlesim 和 RViz 的图形会话。

## 作业约定

- 保留 `base_link` 为父帧、`laser` 为子帧，在 `/tf_static` 发布雷达前移 0.35 m、升高 0.18 m、pitch 为正 10° 的安装位姿。<!-- user-specified -->
- 在 `/turtle1/pose` 回调中更新 `world` 为父帧、`turtle1` 为子帧的动态边。将 `theta` 直接作为 yaw 弧度值。<!-- user-specified -->
- 保留监听器的 1 秒查询周期。沿用课件里的参数方向，以 `base_link` 为 target、`laser` 为 source。<!-- user-specified -->

## 参考索引

- [process.md](process.md) 说明坐标换算、代码调用链和分终端验收步骤。在修改帧方向或演示作业前阅读。
