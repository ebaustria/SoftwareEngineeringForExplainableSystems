# SE4ES_Project_2024
## Update 09.04.2024
Add new hospital world files into the repo under /hospital_gazebo_test.

You can check and test the new world without launching the Tiago robot.

```
roslaunch hospital_gazebo_test hospital_gazebo_test.launch 
```

If you would like to run the Tiago robot in this hospital world, you need to copy all files udner /hospital_gazebo_test/models/ into /pal_gazebo_worlds/models/.
Then copy /hospital_gazebo_test/worlds/hospital.world into /pal_gazebo_worlds/worlds/.

If there is an existing hospital.world in /pal_gazebo_words/, replace it or rename it.


To create the map run the following command:
```
roslaunch tiago_2dnav_gazebo tiago_mapping.launch public_sim:=true world:=hospital gzpose:="-x 0.764686 -y 10.260117 -z 0.0 -R 0.0 -P 0.0 -Y 2.106882"
```

The map can be saved following the commands on this site:
http://wiki.ros.org/Robots/TIAGo/Tutorials/Navigation/Mapping

There is also a launch file for the project which uses the updated start coords of the robot:
```
roslaunch hospital hospital.launch
```

### Docker
Three basic prerequisites must be met in order for a machine to successfully run this project:

1. Ubuntu 20.04
2. ROS Noetic
3. Discrete GPU and/or high-end CPU

In the event that a machine does not meet the first two requirements but is able to meet the third requirement,
the project can still be run with the help of the included Dockerfile. Be sure to install the NVIDIA Container Toolkit
before continuing with the Docker container setup[^1]. Installation instructions can be found at:
https://docs.nvidia.com/datacenter/cloud-native/container-toolkit/latest/install-guide.html

The image can be built and run with the following commands:

```
docker buildx build --ssh default=$SSH_AUTH_SOCK -t hospital .
docker run -it --rm --gpus all --env="DISPLAY" --env="QT_X11_NO_MITSHM=1" --volume="/tmp/.X11-unix:/tmp/.X11-unix:rw" hospital bash
```

Once inside the image, you can `cd` into the repository, source the environment, and (for example) begin mapping
the hospital world:

```
cd se4es_project
source devel/setup.bash
roslaunch tiago_2dnav_gazebo tiago_mapping.launch public_sim:=true world:=hospital gzpose:="-x 0.764686 -y 10.260117 -z 0.0 -R 0.0 -P 0.0 -Y 2.106882"
```

If you have trouble getting the GUIs for RViz and Gazebo to open while in the container, you may need to follow
some of the steps on the page at the following link: http://wiki.ros.org/docker/Tutorials/GUI. Pay special attention
to section 1.

[^1]: The Dockerfile currently only supports Nvidia GPUs. If you have a different kind of GPU, you may be able to find
information on how to integrate it into this project at the following link:
http://wiki.ros.org/action/login/docker/Tutorials/Hardware%20Acceleration. The information that is provided there may
be outdated, however, as is the case with the section on Nvidia GPUs.

# SE4ES_Project_2023
## Installation ROS noetic

Make sure you have finished the installation of ROS. Please check [the official website](https://wiki.ros.org/noetic/Installation/Ubuntu).

## Installation the SE4ES Project

Now you can start install the project workspace.

First, use `git clone` to clone this repository to your computer.

Then, set up ROS package sources and set up the required keys. Check https://wiki.ros.org/Robots/TIAGo/Tutorials for details.

```
sudo apt update
sudo apt install lsb-release # if you haven't already installed lsb-release
sudo sh -c 'echo "deb http://packages.ros.org/ros/ubuntu $(lsb_release -sc) main" > /etc/apt/sources.list.d/ros-latest.list'
sudo apt install curl gnupg # if you haven't already installed curl or gnupg
curl -s https://raw.githubusercontent.com/ros/rosdistro/master/ros.asc | sudo apt-key add -
```

Install the following ROS packages:

```
sudo apt-get update
sudo apt-get install git wget ipython3 python3-rosinstall ros-noetic-desktop-full python3-catkin-tools python3-rosdep python-is-python3 ros-noetic-actionlib-tools ros-noetic-moveit-commander
```

Then, download Tiago packages:

```
cd se4es_project
wget https://raw.githubusercontent.com/pal-robotics/tiago_tutorials/noetic-devel/tiago_public-noetic.rosinstall
rosinstall src /opt/ros/noetic tiago_public-noetic.rosinstall
```

Then check if all dependencies are installed:

```
rosdep update
rosdep install -y --from-paths src --ignore-src --rosdistro noetic --skip-keys "urdf_test omni_drive_controller orocos_kdl pal_filters libgazebo9-dev pal_usb_utils speed_limit_node camera_calibration_files pal_moveit_plugins pal_startup_msgs pal_local_joint_control pal_pcl_points_throttle_and_filter current_limit_controller hokuyo_node dynamixel_cpp pal_moveit_capabilities pal_pcl dynamic_footprint gravity_compensation_controller pal-orbbec-openni2 pal_loc_measure pal_map_manager ydlidar_ros_driver"
```


After this, you can build the code. <br>
You may need to source another file depending on which shell you are using.
If you use ZSH please source ```setup.zsh``` instead of ```setup.bash```
(applies to all setup files in this guide).
```
source /opt/ros/noetic/setup.bash
catkin build -DCATKIN_ENABLE_TESTING=0 -j $(expr `nproc` / 2)
```

Don't forget to source the environment after compiling.
```source ~/se4es_project/devel/setup.bash```

Now you can start run the demo.

## Test the demo

If you have successfully compiled all packages, you can test the demo now.

But first, copy the SE4ES_tutorial.world file into the following directory:

```
cp ~/se4es_project/src/tutorial_se4es_XHRI/worlds/SE4ES_tutorial.world ~/se4es_project/src/pal_gazebo_worlds/worlds/
```

 Then run <b>ONE</b> of the following commands:

 #### 1) Using the full command 
* remember to change the env $HOME to your own path

```
roslaunch tiago_2dnav_gazebo tiago_navigation.launch public_sim:=true map:=$HOME/se4es_project/src/tutorial_se4es_XHRI/tiago_maps/configurations/tutorial_map world:=SE4ES_tutorial
```

#### 2) Using the created launch file
* you have to be in the project root directory
* implicitly executes the command from above by including the tiago_navigation.launch file and passing the required arguments

```
roslaunch se4es.launch
```

You should have launched both Gazebo and Rviz. You can set the navigation destination in Rviz. Check the demo video for details:

![](demo/SE4ES_Demo_.mov)

Notice: If you are using a computer with a non-dedicated GPU and run into issues with the lasers in simulation you would need to change this environment variable:

```
export LIBGL_ALWAYS_SOFTWARE=1
```


## Helpful reference
### ROS tutorials
https://wiki.ros.org/ROS/Tutorials

Please also check the "ROS Tutorials" folder for helpful materials.

### Tiago tutorials
https://wiki.ros.org/Robots/TIAGo/Tutorials



<!--

Already a pro? Just edit this README.md and make it your own. Want to make it easy? [Use the template at the bottom](#editing-this-readme)!

## Add your files

- [ ] [Create](https://docs.gitlab.com/ee/user/project/repository/web_editor.html#create-a-file) or [upload](https://docs.gitlab.com/ee/user/project/repository/web_editor.html#upload-a-file) files
- [ ] [Add files using the command line](https://docs.gitlab.com/ee/gitlab-basics/add-file.html#add-a-file-using-the-command-line) or push an existing Git repository with the following command:

```
cd existing_repo
git remote add origin https://gitlab.mn.tu-dresden.de/cowa442f/se4es_project.git
git branch -M main
git push -uf origin main
```

## Integrate with your tools

- [ ] [Set up project integrations](https://gitlab.mn.tu-dresden.de/cowa442f/se4es_project/-/settings/integrations)

## Collaborate with your team

- [ ] [Invite team members and collaborators](https://docs.gitlab.com/ee/user/project/members/)
- [ ] [Create a new merge request](https://docs.gitlab.com/ee/user/project/merge_requests/creating_merge_requests.html)
- [ ] [Automatically close issues from merge requests](https://docs.gitlab.com/ee/user/project/issues/managing_issues.html#closing-issues-automatically)
- [ ] [Enable merge request approvals](https://docs.gitlab.com/ee/user/project/merge_requests/approvals/)
- [ ] [Set auto-merge](https://docs.gitlab.com/ee/user/project/merge_requests/merge_when_pipeline_succeeds.html)

## Test and Deploy

Use the built-in continuous integration in GitLab.

- [ ] [Get started with GitLab CI/CD](https://docs.gitlab.com/ee/ci/quick_start/index.html)
- [ ] [Analyze your code for known vulnerabilities with Static Application Security Testing (SAST)](https://docs.gitlab.com/ee/user/application_security/sast/)
- [ ] [Deploy to Kubernetes, Amazon EC2, or Amazon ECS using Auto Deploy](https://docs.gitlab.com/ee/topics/autodevops/requirements.html)
- [ ] [Use pull-based deployments for improved Kubernetes management](https://docs.gitlab.com/ee/user/clusters/agent/)
- [ ] [Set up protected environments](https://docs.gitlab.com/ee/ci/environments/protected_environments.html)

***

# Editing this README

When you're ready to make this README your own, just edit this file and use the handy template below (or feel free to structure it however you want - this is just a starting point!). Thanks to [makeareadme.com](https://www.makeareadme.com/) for this template.

## Suggestions for a good README

Every project is different, so consider which of these sections apply to yours. The sections used in the template are suggestions for most open source projects. Also keep in mind that while a README can be too long and detailed, too long is better than too short. If you think your README is too long, consider utilizing another form of documentation rather than cutting out information.

## Name
Choose a self-explaining name for your project.

## Description
Let people know what your project can do specifically. Provide context and add a link to any reference visitors might be unfamiliar with. A list of Features or a Background subsection can also be added here. If there are alternatives to your project, this is a good place to list differentiating factors.

## Badges
On some READMEs, you may see small images that convey metadata, such as whether or not all the tests are passing for the project. You can use Shields to add some to your README. Many services also have instructions for adding a badge.

## Visuals
Depending on what you are making, it can be a good idea to include screenshots or even a video (you'll frequently see GIFs rather than actual videos). Tools like ttygif can help, but check out Asciinema for a more sophisticated method.

## Installation
Within a particular ecosystem, there may be a common way of installing things, such as using Yarn, NuGet, or Homebrew. However, consider the possibility that whoever is reading your README is a novice and would like more guidance. Listing specific steps helps remove ambiguity and gets people to using your project as quickly as possible. If it only runs in a specific context like a particular programming language version or operating system or has dependencies that have to be installed manually, also add a Requirements subsection.

## Usage
Use examples liberally, and show the expected output if you can. It's helpful to have inline the smallest example of usage that you can demonstrate, while providing links to more sophisticated examples if they are too long to reasonably include in the README.

## Support
Tell people where they can go to for help. It can be any combination of an issue tracker, a chat room, an email address, etc.

## Roadmap
If you have ideas for releases in the future, it is a good idea to list them in the README.

## Contributing
State if you are open to contributions and what your requirements are for accepting them.

For people who want to make changes to your project, it's helpful to have some documentation on how to get started. Perhaps there is a script that they should run or some environment variables that they need to set. Make these steps explicit. These instructions could also be useful to your future self.

You can also document commands to lint the code or run tests. These steps help to ensure high code quality and reduce the likelihood that the changes inadvertently break something. Having instructions for running tests is especially helpful if it requires external setup, such as starting a Selenium server for testing in a browser.

## Authors and acknowledgment
Show your appreciation to those who have contributed to the project.

## License
For open source projects, say how it is licensed.

## Project status
If you have run out of energy or time for your project, put a note at the top of the README saying that development has slowed down or stopped completely. Someone may choose to fork your project or volunteer to step in as a maintainer or owner, allowing your project to keep going. You can also make an explicit request for maintainers.
-->