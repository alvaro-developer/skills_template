#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import actionlib
import agv_msgs.msg

activateUDPConexion = False


def agv_Config_callback(msg):
    global activateUDPConexion
    activateUDPConexion = msg.UDPConexionActive


def main():
    rospy.init_node("test_UDPconexion", anonymous=True)

    # Check subscriber activateUDPConexion
    rospy.Subscriber("tx/Config",
                     agv_msgs.msg.AGVConfig, agv_Config_callback)

    clientUDPrx = actionlib.SimpleActionClient(
        "UDPrx", agv_msgs.msg.AGVUDPAction
    )
    clientUDPtx = actionlib.SimpleActionClient(
        "UDPtx", agv_msgs.msg.AGVUDPAction
    )

    rospy.loginfo("Esperando por servidores")
    clientUDPrx.wait_for_server()
    rospy.loginfo("UDPrx listo")
    clientUDPtx.wait_for_server()
    rospy.loginfo("UDPtx listo")

    # create goal message
    goal = agv_msgs.msg.AGVUDPGoal()
    goal.ip = '192.168.51.56'
    goal.port = 7601
    goal.rate = 10

    if not activateUDPConexion:
        rospy.loginfo("Waiting for activation signal!")

    # send goal
    clientUDPrx.send_goal(goal)
    clientUDPtx.send_goal(goal)

    rospy.loginfo("AGV Conected!")

    while not rospy.is_shutdown() and activateUDPConexion:
        rospy.sleep(0.1)

    if clientUDPrx.wait_for_result() and clientUDPrx.wait_for_result():
        rospy.loginfo("UDP Conexion closed")


if __name__ == "__main__":
    main()
