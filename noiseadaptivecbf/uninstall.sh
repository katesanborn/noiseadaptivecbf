#!/bin/bash

echo "=========================="
echo "Removing App noiseadaptivecbf"


LIBPANDA_USER=$(cat /etc/libpanda.d/libpanda_usr)

# Disable the installed services:
echo " - Disabling startup scripts..."
systemctl disable noiseadaptivecbf


# Here is where we remove scripts, services, etc.
echo " - Removing scripts..."
cd
if [ "x"`systemctl list-units | grep -c noiseadaptivecbf.service` = "x1" ]; then
    echo "Uninstalling noiseadaptivecbf.service"

    source /home/$LIBPANDA_USER/catkin_ws/devel/setup.bash
    rosrun robot_upstart uninstall noiseadaptivecbf
fi

systemctl daemon-reload # if needed
