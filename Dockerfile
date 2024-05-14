FROM osrf/ros:noetic-desktop-full-focal

LABEL com.nvidia.volumes.needed="nvidia_driver"
ENV DEBIAN_FRONTEND=noninteractive
ENV PATH /usr/local/nvidia/bin:${PATH}
ENV LD_LIBRARY_PATH /usr/local/nvidia/lib:/usr/local/nvidia/lib64:${LD_LIBRARY_PATH}
ENV NVIDIA_DRIVER_CAPABILITIES=all

RUN apt-get update && apt-get -y install tzdata

RUN apt-get update \
    && apt-get install -y build-essential \
    gcc \
    g++ \
    gdb \
    clang \
    make \
    ninja-build \
    cmake \
    autoconf \
    automake \
    libtool \
    valgrind \
    locales-all \
    dos2unix \
    rsync \
    tar \
    python \
    python-dev \
    && apt-get clean

# Set up ROS package sources and set up the required keys.
RUN apt-get update && \
    apt-get install -y lsb-release && \
    sh -c 'echo "deb http://packages.ros.org/ros/ubuntu $(lsb_release -sc) main" > /etc/apt/sources.list.d/ros-latest.list' && \
    apt-get install -y curl gnupg && \
    curl -s https://raw.githubusercontent.com/ros/rosdistro/master/ros.asc | sudo apt-key add -

# Install ROS packages.
RUN apt-get update && \
    apt-get install -y git wget ipython3 python3-rosinstall ros-noetic-desktop-full python3-catkin-tools \
    python3-rosdep python-is-python3 ros-noetic-actionlib-tools ros-noetic-moveit-commander ros-noetic-actionlib \
    ros-actionlib-msgs ros-noetic-behaviortree-cpp-v3

# Clone the project
RUN ssh-keyscan gitlab.mn.tu-dresden.de > /etc/ssh/ssh_known_hosts
RUN --mount=type=ssh git clone git@gitlab.mn.tu-dresden.de:cowa442f/se4es_project.git && cd se4es_project && \
    git fetch && git checkout hospital/master

# Download Tiago packages.
RUN cd se4es_project && \
    wget https://raw.githubusercontent.com/pal-robotics/tiago_tutorials/noetic-devel/tiago_public-noetic.rosinstall && \
    rosinstall src /opt/ros/noetic tiago_public-noetic.rosinstall

# Check if all dependencies are installed.
RUN cd se4es_project && rosdep update && \
    rosdep install -y --from-paths src --ignore-src --rosdistro noetic --skip-keys \
    "urdf_test omni_drive_controller orocos_kdl pal_filters libgazebo9-dev pal_usb_utils speed_limit_node \
    camera_calibration_files pal_moveit_plugins pal_startup_msgs pal_local_joint_control \
    pal_pcl_points_throttle_and_filter current_limit_controller hokuyo_node dynamixel_cpp pal_moveit_capabilities \
    pal_pcl dynamic_footprint gravity_compensation_controller pal-orbbec-openni2 pal_loc_measure pal_map_manager \
    ydlidar_ros_driver"

SHELL ["/bin/bash", "-c"]

# Build.
RUN cd se4es_project && source /opt/ros/noetic/setup.bash && \
    catkin build -DCATKIN_ENABLE_TESTING=0 -j $(expr `nproc` / 2)

# Source the environment.
RUN source se4es_project/devel/setup.bash

# Copy models and world files.
RUN cp se4es_project/src/tutorial_se4es_XHRI/worlds/SE4ES_tutorial.world se4es_project/src/pal_gazebo_worlds/worlds/ && \
    cp -a se4es_project/src/hospital_gazebo_test/models/. se4es_project/src/pal_gazebo_worlds/models/ && \
    cp se4es_project/src/hospital_gazebo_test/worlds/hospital.world se4es_project/src/pal_gazebo_worlds/worlds/
