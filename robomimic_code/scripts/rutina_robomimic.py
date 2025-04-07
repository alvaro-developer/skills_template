#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import rospy
import actionlib
from std_msgs.msg import Float64
from geometry_msgs.msg import Point
from geometry_msgs.msg import PoseStamped, Pose
from geometry_msgs.msg import TransformStamped
from visualization_msgs.msg import Marker
from std_srvs.srv import Trigger, TriggerResponse, TriggerRequest
from std_msgs.msg import ColorRGBA, Bool, Int16
import skills_msgs.msg
import tf2_ros
from tf.transformations import quaternion_from_euler
import csv
import std_msgs.msg
import os
import math
import copy

tfBuffer = tf2_ros.Buffer(cache_time=rospy.Duration(20), debug=False)

tfbroadcaster = tf2_ros.TransformBroadcaster()

msg_profiling = std_msgs.msg.Bool()
msg_profiling.data = True

marker_pub = rospy.Publisher("trajectory_markers_cut", Marker, queue_size=100)

speed_pub = rospy.Publisher("gp7_tool0_velocity_magnitude", Float64, queue_size=10)

# Publicar los puntos en un topic
pub = rospy.Publisher("puntos_raster", Pose, queue_size=10)
pub2 = rospy.Publisher("puntos_reales", TransformStamped, queue_size=10)

articular_homing = "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/art_homing.csv"
manual_mode = False
modes = 0

def csv_to_pose(url_file):
    """
    Convierte un archivo .csv en una lista de TransformStamped.

    Args:
        url_file (str): La ruta del archivo .csv.

    Returns:
        list: La lista de TransformStamped.
    """
    try:
        original = []

        with open(url_file, "r") as file:
            csv_reader = csv.reader(file)
            for line in csv_reader:
                if line[0][0].isdigit():
                    line_array = line[0].split(" ")
                    original.append(line_array)

        original_tf = []
        for point in original:
            transform = TransformStamped()
            transform.transform.translation.x = float(point[1])
            transform.transform.translation.y = float(point[2])
            transform.transform.translation.z = float(point[3])
            transform.transform.rotation.x = float(point[4])
            transform.transform.rotation.y = float(point[5])
            transform.transform.rotation.z = float(point[6])
            transform.transform.rotation.w = float(point[7])
            original_tf.append(transform)

        pose_stamped_list = []
        for transform in original_tf:
            pose_stamped = PoseStamped()
            pose_stamped.pose.position.x = transform.transform.translation.x
            pose_stamped.pose.position.y = transform.transform.translation.y
            pose_stamped.pose.position.z = transform.transform.translation.z
            pose_stamped.pose.orientation.x = transform.transform.rotation.x
            pose_stamped.pose.orientation.y = transform.transform.rotation.y
            pose_stamped.pose.orientation.z = transform.transform.rotation.z
            pose_stamped.pose.orientation.w = transform.transform.rotation.w
            pose_stamped_list.append(pose_stamped)

        return pose_stamped_list
    except Exception as e:
        rospy.logerr("csv to pose error: %s", e)
        return []

# Función para cancelar el movimiento del robot
def cancel_robot_motion(clientmoveto):
    if clientmoveto.get_state() in [actionlib.GoalStatus.ACTIVE, actionlib.GoalStatus.PENDING]:
        rospy.loginfo("Cancelando movimiento del robot.")
        clientmoveto.cancel_goal()

# Callback para el topic 'manual_mode'
# def manual_mode_callback(msg, arg):
#     global manual_mode, articular_homing
#     clientmoveto = arg
#     if msg.data and not manual_mode:
#         manual_mode = msg.data
#         rospy.logerr("Manual mode activated")
#         cancel_robot_motion(clientmoveto)
#     else:
#         manual_mode = msg.data
        
# Callback para el topic 'modes'
def modes_callback(msg, arg):
    global modes, articular_homing
    clientmoveto = arg
    if msg.data != modes:
        modes = msg.data
        rospy.logerr("Manual mode activated")
        cancel_robot_motion(clientmoveto)

def execute_trajectory(
    path, spd, spd_travel, num_fast, clientreader, clientmoveto
):

    try:
        for i in range(num_fast):
            goalreader = skills_msgs.msg.AITIIP_FileReaderGoal()
            goalmoveto = skills_msgs.msg.MoveToGoal()
            rospy.sleep(1)
            goalreader.path = path
            clientreader.send_goal(goalreader)
            if clientreader.wait_for_result():
                rospy.loginfo("Reading finished Movement %i" % (i + 1))

            # rospy.sleep(1)
            goalmoveto = clientreader.get_result()
            
            rospy.loginfo(f"Goal: {goalmoveto}")

            pose_array_markers(goalmoveto.points, marker_pub, goalmoveto.frame_id)
            goalmoveto.cartesian = True
            initial_point = goalmoveto.points[i]
            # initial_point.position.z = initial_point.position.z
            goalmoveto.points = [initial_point]
            goalmoveto.velocity_factor = spd_travel
            goalmoveto.endeffector = "tool"
            goalmoveto.frame_id = goalmoveto.frame_id
            goalmoveto.cartesian_speed_limit = spd_travel
            goalmoveto.planning_group = "gp7"
            # goalmoveto.desired_velocities = [spd_travel] * len(goalmoveto.points)

            # print(f"Path: {path}")
            # print(f"Goal: {goalmoveto}")
            clientmoveto.send_goal(goalmoveto)
            rospy.loginfo(
                "Moving at %0.0fmm/min" % (goalmoveto.cartesian_speed_limit * 60 * 1000)
            )
            if clientmoveto.wait_for_result():
                rospy.loginfo("Trayectory Success %i" % (i + 1))

        if True:
            goalreader = skills_msgs.msg.AITIIP_FileReaderGoal()
            goalmoveto = skills_msgs.msg.MoveToGoal()
            rospy.sleep(1)
            goalreader.path = path
            clientreader.send_goal(goalreader)
            if clientreader.wait_for_result():
                rospy.loginfo("Reading finished Movement %i" % (num_fast + 1))

            goalmoveto = clientreader.get_result()
            
            pose_array_markers(goalmoveto.points, marker_pub, goalmoveto.frame_id)
            goalmoveto.cartesian = True
            goalmoveto.points = goalmoveto.points[num_fast:]
            goalmoveto.velocity_factor = spd
            goalmoveto.endeffector = "tool"
            goalmoveto.frame_id = goalmoveto.frame_id
            goalmoveto.cartesian_speed_limit = spd
            goalmoveto.planning_group = "gp7"
            # goalmoveto.desired_velocities = [spd] * len(goalmoveto.points)

            # print(f"Path: {path}")
            # print(f"Goal: {goalmoveto}")
            if True:
                clientmoveto.send_goal(goalmoveto)
                rospy.loginfo(
                    "Moving at %0.0fmm/min" % (goalmoveto.cartesian_speed_limit * 60 * 1000)
                )
                if clientmoveto.wait_for_result():
                    rospy.loginfo("Trayectory Success %i" % (num_fast + 1))
    except Exception as e:
        rospy.logerr("Execute trajectory error: %s", e)
        
def execute_joint_trajectory(
    path, clientreader, clientmoveto
):
    try:
        goalreader = skills_msgs.msg.AITIIP_FileReaderGoal()
        goalmoveto = skills_msgs.msg.MoveToGoal()
        rospy.sleep(1)
        goalreader.path = path
        rospy.logwarn("Path: %s", path)
        
        clientreader.send_goal(goalreader)
        
        
        if clientreader.wait_for_result():
            rospy.loginfo("Reading Articular Movement finished")

        result = clientreader.get_result()
        
        
        rospy.loginfo("Articular poses: %s", result.articular_pose)
        
        goalmoveto.planning_group = "gp7"
        goalmoveto.frame_id = result.frame_id  # Asumimos un marco de referencia base
        goalmoveto.endeffector = "tool"
        goalmoveto.points = []  # Se llenará con las posiciones articulares
        goalmoveto.desired_velocities = []  # Se puede llenar si se desean velocidades específicas
        goalmoveto.articular_pose = result.articular_pose  # Asumimos que el resultado contiene la pose articular
        goalmoveto.cartesian = result.cartesian
        goalmoveto.velocity_factor = result.velocity_factor
        goalmoveto.acceleration_factor = result.acceleration_factor
        goalmoveto.desired_velocities = [result.velocity_factor] * len(goalmoveto.points)

        if True:
            # Enable motors if they are not 
            subscribe_to_motion_topics()
            clientmoveto.send_goal(goalmoveto)
            rospy.loginfo(
                "Moving with velocity: %0.2f m/s" 
                % (goalmoveto.velocity_factor)
            )
            if clientmoveto.wait_for_result():
                trajectory_result = clientmoveto.get_result()
                rospy.loginfo("Joint Trayectory Success %s", clientmoveto.get_result())
                # Aquí podrías hacer algo con trajectory_result.trajectory si es necesario
    except Exception as e:
        rospy.logerr("Joint trajectory error: %s", e)

def execute_adp_trajectory(
    path, clientreader, clientmoveto
):

    try:
        goalreader = skills_msgs.msg.AITIIP_FileReaderGoal()
        goalmoveto = skills_msgs.msg.MoveToGoal()
        rospy.sleep(1)
        goalreader.path = path
        clientreader.send_goal(goalreader)
        if clientreader.wait_for_result():
            rospy.loginfo("Reading Trayectory finished")

        goalmoveto = clientreader.get_result()
        
        rospy.loginfo("Number of Points: %s", len(goalmoveto.points))
        
        pose_array_markers(goalmoveto.points, marker_pub, goalmoveto.frame_id)
        goalmoveto.cartesian = goalmoveto.cartesian
        goalmoveto.points = goalmoveto.points
        goalmoveto.velocity_factor = goalmoveto.velocity_factor
        goalmoveto.acceleration_factor = goalmoveto.acceleration_factor
        goalmoveto.endeffector = "tool"
        goalmoveto.frame_id = goalmoveto.frame_id
        goalmoveto.planning_group = "gp7"
        # goalmoveto.desired_velocities = [goalmoveto.velocity_factor] * len(goalmoveto.points)
        goalmoveto.desired_velocities = goalmoveto.desired_velocities

        # print(f"Path: {path}")
        # print(f"Goal: {goalmoveto}")
        if True:
            # Enable motors if they are not 
            subscribe_to_motion_topics()
            clientmoveto.send_goal(goalmoveto)
            rospy.loginfo(
                "Moving at %0.0f mm/min" % (goalmoveto.velocity_factor * 60 * 1000)
            )
            if clientmoveto.wait_for_result():
                rospy.loginfo("Trayectory Success %s", clientmoveto.get_result())
    except Exception as e:
        rospy.logerr("Adp trajectory error: %s", e)

def send_movement(clientmoveto, goalmoveto, points, speed):
    """Envia una nueva trayectoria basada en los puntos y la velocidad."""
    goalmoveto.points = points
    # goalmoveto.desired_velocities = [speed] * len(points)
    goalmoveto.cartesian = True
    goalmoveto.endeffector = "tool"
    goalmoveto.planning_group = "gp7"
    goalmoveto.velocity_factor = 2
    goalmoveto.cartesian_speed_limit = 2
    goalmoveto.acceleration_factor = 2
    goalmoveto.frame_id = "user"

    rate = rospy.Rate(100)  # Frecuencia de publicación en Hz

    # Variables para almacenar la posición y tiempo anteriores
    last_pose = get_current_pose()
    last_time = last_pose.header.stamp
    next_pub_time = last_time + rospy.Duration(0.5)  # Próxima publicación en un segundo

    clientmoveto.send_goal(goalmoveto)
    rospy.loginfo(f"Moviendo a {len(points)} puntos con velocidad {speed}...")

    # Publicar la magnitud de la velocidad lineal cíclicamente mientras el movimiento esté en progreso
    while clientmoveto.get_state() == actionlib.GoalStatus.ACTIVE:
        current_pose = get_current_pose()
        current_time = current_pose.header.stamp

        # Publicar la velocidad si ha pasado al menos 1 segundo
        if current_time >= next_pub_time:

            # Calcular el tiempo transcurrido
            delta_time = (current_time - last_time).to_sec()
            if delta_time > 0:
                # Calcular el desplazamiento en cada eje
                delta_x = current_pose.pose.position.x - last_pose.pose.position.x
                delta_y = current_pose.pose.position.y - last_pose.pose.position.y
                delta_z = current_pose.pose.position.z - last_pose.pose.position.z

                speed = Float64()

                # Calcular la magnitud de la velocidad lineal
                linear_speed = (
                    math.sqrt(delta_x**2 + delta_y**2 + delta_z**2) / delta_time
                )

                speed.data = linear_speed

                # Crear y publicar el mensaje de velocidad
                speed_pub.publish(speed)
                rospy.sleep(0.001)

            # Actualizar la posición y tiempo anteriores
            last_pose = current_pose
            last_time = current_time
            next_pub_time = current_time + rospy.Duration(
                0.5
            )  # Actualizar para el siguiente segundo

            rate.sleep()

    clientmoveto.wait_for_result()
    if clientmoveto.wait_for_result():
        rospy.loginfo("Trayectory Success")


def get_current_pose(base="user", target="gp7_tool0", offset=[0, 0, 0]):
    """
    Get the current pose of the robot's end effector relative to a target object.

    Returns:
        PoseStamped: The current pose of the robot's end effector.
    """
    try:
        tf = tfBuffer.lookup_transform(base, target, rospy.Time(0))
        poseStamped = PoseStamped()
        poseStamped.header.frame_id = base
        poseStamped.header.stamp = tf.header.stamp
        poseStamped.pose.position.x = tf.transform.translation.x + offset[0]
        poseStamped.pose.position.y = tf.transform.translation.y + offset[1]
        poseStamped.pose.position.z = tf.transform.translation.z + offset[2]
        poseStamped.pose.orientation.x = tf.transform.rotation.x
        poseStamped.pose.orientation.y = tf.transform.rotation.y
        poseStamped.pose.orientation.z = tf.transform.rotation.z
        poseStamped.pose.orientation.w = tf.transform.rotation.w
        return poseStamped
    except Exception as e:
        rospy.logerr(
            "Failed to get transform between gp7_tool0 and user: %s" % str(e)
        )



def pose_array_frames(pose_array, marker_pub, color, type=""):
    id_point = 1
    scale = 0.01
    marker = Marker()
    marker.header.stamp = rospy.Time.now()
    marker.header.frame_id = "user"
    marker.id = id_point
    if type == "":
        marker.type = marker.POINTS
        marker.action = Marker.ADD
        marker.scale.x = 0.01  # Adjust as needed for strip width

        # Add points from PoseArray to Marker
        for pose in pose_array:
            point = Point()
            point.x = pose.pose.position.x
            point.y = pose.pose.position.y
            point.z = pose.pose.position.z
            marker.points.append(point)

        # Set color (RGBA)
        marker.color = ColorRGBA()
        marker.color.r = color[0]  # Red
        marker.color.g = color[1]  # Green
        marker.color.b = color[2]  # Blue
        marker.color.a = 1.0  # Alpha (opacity)

        # Publish the marker
        marker_pub.publish(marker)
        id_point += 1
    elif type == "profiling":
        marker.type = marker.LINE_STRIP
        marker.action = Marker.ADD
        marker.scale.x = scale  # Adjust as needed for strip width
        marker.scale.y = scale  # Adjust as needed for strip width
        marker.scale.z = scale  # Adjust as needed for strip width

        # Add points from PoseArray to Marker
        for pose in pose_array:
            point = Point()
            point.x = pose.pose.position.x
            point.y = pose.pose.position.y
            point.z = pose.pose.position.z
            marker.points.append(point)

        # Set color (RGBA)
        marker.color = ColorRGBA()
        marker.color.r = color[0]  # Red
        marker.color.g = color[1]  # Green
        marker.color.b = color[2]  # Blue
        marker.color.a = 1.0  # Alpha (opacity)

        # Publish the marker
        marker_pub.publish(marker)
        id_point += 1
    elif type == "hole":
        for pose in pose_array:
            marker_hole = Marker()
            marker_hole.header.stamp = rospy.Time.now()
            marker_hole.header.frame_id = "user"
            marker_hole.id = id_point
            marker_hole.ns = "frames"
            marker_hole.type = marker.CUBE
            marker_hole.action = Marker.ADD
            marker_hole.pose = pose
            marker_hole.scale.x = scale
            marker_hole.scale.y = scale
            marker_hole.scale.z = scale * 10
            marker_hole.color.a = 0.1
            marker_hole.color.r = color[0]
            marker_hole.color.g = color[1]
            marker_hole.color.b = color[2]
            marker_pub.publish(marker_hole)
            # Publicar el marcador
            rospy.sleep(0.001)
            id_point += 1


def pose_array_markers(pose_array, marker_pub, frame_id, id=0):
    marker = Marker()
    marker.header.stamp = rospy.Time.now()
    marker.header.frame_id = frame_id
    marker.id = id
    marker.ns = "trayectoria"
    marker.type = Marker.LINE_STRIP  # Cambiado a LINE_STRIP
    marker.action = Marker.ADD
    marker.scale.x = 0.001  # Ajustar según el grosor de la línea
    marker.scale.y = 0.001  # Ajustar según el grosor de la línea
    marker.scale.z = 0.001  # Ajustar según el grosor de la línea
    marker.pose.orientation.w = 1.0

    # rospy.loginfo("Publicando %i marcadores de trayectoria", len(pose_array))
    # rospy.loginfo("Markers: %s", pose_array)

    # Añadir puntos del PoseArray al Marker como una línea continua
    for pose in pose_array:
        point = Point()
        point.x = pose.position.x
        point.y = pose.position.y
        point.z = pose.position.z
        marker.points.append(point)

    # Establecer color (RGBA)
    marker.color = ColorRGBA()
    marker.color.r = 1.0  # Rojo
    marker.color.g = 0.0  # Verde
    marker.color.b = 0.0  # Azul
    marker.color.a = 1  # Alpha (opacidad)

    # Publicar el marcador
    rospy.sleep(0.1)
    marker_pub.publish(marker)
    rospy.sleep(0.1)


def get_topics_with_status(pattern):
    """
    Get a list of topics that match the specified pattern.

    Args:
        pattern (str): The pattern to match against topic names.

    Returns:
        list: A list of topics that match the specified pattern.
    """
    # Get list of all topics
    topics = rospy.get_published_topics()

    # Filter topics based on desired pattern
    motion_status_topics = []
    for topic, _ in topics:
        if pattern in topic:
            motion_status_topics.append(topic)
            rospy.loginfo(f"Robot {topic.split('/')[1]} detected")

    # rospy.loginfo("Subscribers ready in topics: %s", self._motion_status_topics)

    return motion_status_topics


def subscribe_to_motion_topics():
    """
    Subscribes to motion status topics of every robot and initializes necessary variables.

    Returns:
        list: A list of subscribers created for each motion status topic.
    """
    motion_status_topics = get_topics_with_status("robot_status")

    # print(f"Subscribing to {motion_status_topics}")

    subscribers = []
    for topic, index in zip(motion_status_topics, range(len(motion_status_topics))):
        topic_name = topic
        # rospy.loginfo(f"Subscribing to {topic_name}")

        ns = topic.split("/")[1]
        # rospy.loginfo(f"Waiting for service /{ns}/robot_enable")
        rospy.wait_for_service("robot_enable")
        client = rospy.ServiceProxy("robot_enable", Trigger)
        request = TriggerRequest()
        r = client(request)
        if r.success:
            rospy.loginfo(f"\033[92mRobot {ns} enabled\033[0m")
        else:
            while not r.success:
                rospy.loginfo(f"\033[91mRobot {ns} could not be enabled\033[0m")
                rospy.sleep(1)
                r = client()
                if r.success:
                    rospy.loginfo(f"\033[92mRobot {ns} enabled\033[0m")

    return subscribers


def main():
    #! INICIALIZACION ###########################################################################################################################

    global msg_profiling
    global marker_pub
    global articular_homing
    global modes
    global manual_mode
    
    blackboard = False

    clientreader = actionlib.SimpleActionClient(
        "file_reader", skills_msgs.msg.AITIIP_FileReaderAction
    )
    clientmoveto = actionlib.SimpleActionClient(
        "MoveTo", skills_msgs.msg.MoveToAction
    )
    
    rospy.loginfo("Esperando por servidores")
    clientreader.wait_for_server()
    rospy.loginfo("File Reader listo")
    clientmoveto.wait_for_server()
    rospy.loginfo("MoveTo listo")

    subscribe_to_motion_topics()

    # goalreader = skills_msgs.msg.AITIIP_FileReaderGoal()
    # goalmoveto = skills_msgs.msg.MoveToGoal()

    # rospy.Subscriber("manual_mode", Bool, manual_mode_callback, clientmoveto)
    rospy.Subscriber("modes", Int16, modes_callback, clientmoveto)

    rospy.loginfo("Servers ready")

    if not rospy.is_shutdown():
       
        #! MOVIMIENTO ###########################################################################################################################
        rospy.loginfo("Homing")
        rospy.sleep(1)
        
        # * Ruta * #
        execute_joint_trajectory(
            articular_homing,
            clientreader,
            clientmoveto
        )
        
        rospy.loginfo("Homing Finished")
        rospy.sleep(1)
        
        while not rospy.is_shutdown():
            while modes != 0: #or not manual_mode:
                rospy.logwarn("Modo %i activated", modes)
                if modes == 1:
                    rospy.loginfo("Homing")
                    # * Ruta * #
                    execute_joint_trajectory(
                        articular_homing,
                        clientreader,
                        clientmoveto
                    )
                    rospy.loginfo("Ruta grande")
                    if modes == 1:
                        # * Ruta * #
                        execute_adp_trajectory(
                            "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/big_area_1.csv",
                            clientreader,
                            clientmoveto
                        )        
                    if modes == 1:
                        # * Ruta * #
                        execute_adp_trajectory(
                            "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/big_area_2.csv",
                            clientreader,
                            clientmoveto
                        )        
                    rospy.sleep(1)
                elif modes == 2:
                    rospy.loginfo("Homing")
                    # * Ruta * #
                    execute_joint_trajectory(
                        articular_homing,
                        clientreader,
                        clientmoveto
                    )
                    rospy.loginfo("Logos: ROBOMIMIC")
                    if modes == 2:
                        # * Ruta * #
                        execute_adp_trajectory(
                            "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/robomimic.csv",
                            clientreader,
                            clientmoveto
                        )        
                    rospy.sleep(1)
                elif modes == 3:
                    rospy.loginfo("Homing")
                    # * Ruta * #
                    execute_joint_trajectory(
                        articular_homing,
                        clientreader,
                        clientmoveto
                    )
                    rospy.loginfo("Logos: AITIIP")
                    # * Ruta * #
                    if modes == 3:
                        execute_adp_trajectory(
                            "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/aitiip.csv",
                            clientreader,
                            clientmoveto
                        )        
                    rospy.sleep(1)
                elif modes == 4:
                    rospy.loginfo("Homing")
                    # * Ruta * #
                    execute_joint_trajectory(
                        articular_homing,
                        clientreader,
                        clientmoveto
                    )
                    # * Ruta * #
                    if modes == 4:
                        if blackboard:
                            rospy.loginfo("Trajectoria de limpieza 1")    
                            execute_adp_trajectory(
                                "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/clean_blackboard_1.csv",
                                clientreader,
                                clientmoveto
                            )
                            blackboard = False
                        else:
                            rospy.loginfo("Trajectoria de limpieza 2")    
                            execute_adp_trajectory(
                                "/home/dummytool/ws_acroba/src/robomimic/robomimic_code/paths/clean_blackboard_2.csv",
                                clientreader,
                                clientmoveto
                            )
                            blackboard = True
                    rospy.sleep(1)
                    
            if modes == 0: # and manual_mode:
                rospy.logwarn("Homing")
                # * Ruta * #
                execute_joint_trajectory(
                    articular_homing,
                    clientreader,
                    clientmoveto
                )
                rospy.logwarn("Manual Mode Activated")
                rospy.loginfo("Dibuje la trayectoria")
                
            while modes == 0:
                rospy.sleep(1)
                            

        rospy.spin()
            

if __name__ == "__main__":

    # rospy.sleep(5)

    rospy.init_node("test_feria_demo")

    listener = tf2_ros.TransformListener(tfBuffer)

    main()
