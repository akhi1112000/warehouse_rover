FROM osrf/ros:jazzy-desktop-full

WORKDIR /ws

COPY src ./src

RUN apt-get update && \
    rosdep update && \
    rosdep install --from-paths src --ignore-src -y && \
    rm -rf /var/lib/apt/lists/*

RUN . /opt/ros/jazzy/setup.sh && \
    colcon build