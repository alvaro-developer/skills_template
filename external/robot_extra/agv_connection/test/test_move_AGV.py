#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import actionlib
import agv_msgs.msg

activateUDPConexion = False
currentSpeedX = 0
currentSpeedY = 0
currentSpeedRot = 0
currentPosX = 0
currentPosY = 0
currentRot = 0
currentAuto = False
currentArmed = False
currentCenteredStop = False
currentPlatformUp = False
currentPlatformDown = False
currentLocated = False
currentUpperElevationLimit = False
currentLowerElevationLimit = False
currentElevation = 0
currentNode = 0


def agv_Info_callback(msg):
    global activateUDPConexion, currentSpeedX, currentSpeedY
    global currentSpeedRot, currentPosX, currentPosY, currentRot
    global currentAuto, currentArmed, currentCenteredStop, currentPlatformUp
    global currentPlatformDown, currentLocated, currentUpperElevationLimit
    global currentLowerElevationLimit, currentElevation, currentTarget, currentNode

    # msg.Watchdog1 #byte 0, heartbeat like
    # byte [2-3],int 2 bytes, actual node where the agv is
    currentNode = msg.CurrentStation
    # byte [4-5],int 2 bytes, node where the agv is going
    currentTarget = msg.TargetStation
    # byte [6-7],int 2 bytes, actual platform elevation
    currentElevation = msg.CurrentElevation
    # msg.ActivateSound #byte.bit 52.7, bool, if sound is active
    currentSpeedX = msg.SpeedX  # byte [28-31],real, x axis speed
    currentSpeedY = msg.SpeedY  # byte [32-35],real, y axis speed
    currentSpeedROT = msg.SpeedROT  # byte [36-39],real, angular axis speed
    currentPosX = msg.PosX  # byte [40-43], real, actual x axis position
    currentPosY = msg.PosY  # byte [44-47], real, actual y axis position
    currentRot = msg.Rot  # byte [48-51], real, actual angular position
    currentAuto = msg.AutoMode  # byte.bit 52.0, bool, if agv is in automatic mode
    currentArmed = msg.ArmedVehicle  # byte.bit 53.4, bool, if AGV is arm
    # byte.bit 59.2,bool, if the agv is centered about the code
    currentCenteredStop = msg.CenteredStop
    currentPlatformUp = msg.ElevationUp  # byte.bit 59.7,bool, if the platform is up
    # byte.bit 60.0,bool, if the platform is up
    currentPlatformDown = msg.ElevationDown
    # byte.bit 60.6,bool, if the agv is located about bluetics
    currentLocated = msg.AGVLocated
    # msg.Rearm #byte.bit 60.7,bool, if the rearm button is preshed
    # byte.bit 61.0,bool, mechanic upper limit
    currentUpperElevationLimit = msg.UpperElevationLimit
    # byte.bit 61.1,bool, mechanic lower limit
    currentLowerElevationLimit = msg.LowerElevationLimit
    # msg.OutSFSafetyOutput #
    # msg.OutSFSafetyOK #bool
    # msg.Watchdog2 #last , heartbeat like


def main():
    rospy.init_node("test_AGVMoveto", anonymous=True)

    charge = False

    palletX = 3.005  # 2.762  # 2.65  # 2.767
    palletY = 6.570  # 5.767  # 5.75  # 5.715
    palletRot = 88   # 89

    chargeStationX = -2.509   # 2.65  # 2.767
    chargeStationY = 0.142  # 0.042  # 5.75  # 5.715
    chargeStationRot = 89

    numero = 0
    numero0 = 0
    # while not (numero0 == 1 or numero0 == 2):
    #     numero0 = 0
    #     numero0_str = input(
    #         "Please, choose: \n 1: Start the program \n 2: Finish the program \n")
    #     while not (numero0 == 1 or numero0 == 2):
    #         try:
    #             numero0_str = input(
    #                 "Wrong format start, try again. \n")
    #             numero0 = int(numero0_str)
    #         except ValueError:
    #             rospy.logwarn("En carácter ingresado no es un número")

    numero = 0
    numero_str = input(
        "Please, choose: \n 1: Send to pallet station \n 2: Send to changing station \n")
    while not (numero == 1 or numero == 2):
        try:
            # numero_str = input(
            #     "Wrong format target, try again. \n")
            numero = int(numero_str)
        except ValueError:
            rospy.logwarn("En carácter ingresado no es un número")

    if numero == 2:
        charge = True

    if charge:
        targetX = chargeStationX
        targetY = chargeStationY
        targetRot = chargeStationRot
        _safetyStatus = 1
    else:
        targetX = palletX
        targetY = palletY
        targetRot = palletRot
        _safetyStatus = 1

    speed = 0.03

    # Init msgs
    msgConfig = agv_msgs.msg.AGVConfig()

    msgConfig.ElevMax = 250
    msgConfig.ResetSafety = False
    msgConfig.EnableMovement = True
    msgConfig.EnableElevation = True
    msgConfig.Center_Order = False
    msgConfig.EnableSound = False
    msgConfig.SaveNodeConfirmation = True
    msgConfig.NodeQuantity = 0
    msgConfig.VelocityControl = False
    msgConfig.EnableCharge = False
    msgConfig.IP = [192, 168, 51, 245]
    msgConfig.UDPConexionActive = True

    msgNode = agv_msgs.msg.AGVNodeControl()

    msgNode.TargetStation = 0
    msgNode.SafetyStatus = 2
    msgNode.Speed = speed
    msgNode.x = [0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    msgNode.y = [0, 0, 0, 0, 0, 0, 0, 0,
                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    msgNode.angle = [0, 0, 0, 0, 0, 0, 0, 0,
                     0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]

    msgElev = agv_msgs.msg.AGVElevationControl()

    msgElev.ElevUp = False
    msgElev.ElevDown = False

    # Check subscriber
    rospy.Subscriber("rx/Info",
                     agv_msgs.msg.AGVInfo, agv_Info_callback)
    pubConfig = rospy.Publisher(
        "tx/Config", agv_msgs.msg.AGVConfig, queue_size=10)
    pubNode = rospy.Publisher(
        "tx/NodeControl", agv_msgs.msg.AGVNodeControl, queue_size=10)
    pubElev = rospy.Publisher(
        "tx/ElevationControl", agv_msgs.msg.AGVElevationControl, queue_size=10)

    pubElev.publish(msgElev)
    pubNode.publish(msgNode)
    pubConfig.publish(msgConfig)

    rospy.sleep(1)

    if not rospy.is_shutdown() and \
            currentLocated and currentArmed and currentAuto:
        if charge:
            rospy.loginfo(
                "Movement to charging station will be launched in 5 seconds")
        else:
            rospy.loginfo(
                "Movement to pallet station will be launched in 5 seconds")
        rospy.sleep(5)

    if not rospy.is_shutdown() and \
            currentLocated and currentArmed and currentAuto:
        rospy.loginfo("Launching traveling")

        nodes = 0
        msgNode.x[nodes] = currentPosX
        msgNode.y[nodes] = currentPosY
        msgNode.angle[nodes] = int(currentRot)

        nodes += 1
        msgNode.x[nodes] = 0
        msgNode.y[nodes] = msgNode.y[nodes-1]
        msgNode.angle[nodes] = msgNode.angle[nodes-1]

        nodes += 1
        if targetX > 0:
            msgNode.x[nodes] = targetX - 3
        else:
            msgNode.x[nodes] = targetX + 3
        msgNode.y[nodes] = targetY
        msgNode.angle[nodes] = targetRot

        nodes += 1
        msgNode.x[nodes] = targetX
        msgNode.y[nodes] = targetY
        msgNode.angle[nodes] = targetRot

        nodes += 1
        msgConfig.NodeQuantity = nodes
        msgNode.SafetyStatus = _safetyStatus
        msgNode.TargetStation = nodes

        # publish moveto
        pubConfig.publish(msgConfig)
        pubNode.publish(msgNode)

        # wait for destination
        rospy.loginfo("Traveling")
        rospy.sleep(5)
        while not currentNode:
            rospy.sleep(0.1)

        if charge:
            rospy.loginfo("On charging station")
        else:
            rospy.loginfo("On station: " + str(currentTarget))

        if charge:
            rospy.loginfo("Enable Charge")
            msgConfig.EnableCharge = True
            pubConfig.publish(msgConfig)
        else:
            # wait for centering
            rospy.loginfo("Centering")
            msgConfig.Center_Order = True
            pubConfig.publish(msgConfig)
            while not currentCenteredStop:
                rospy.loginfo("Waiting for centering")
                rospy.sleep(0.1)

            msgConfig.Center_Order = False
            msgConfig.EnableMovement = False
            msgConfig.EnableElevation = True
            pubConfig.publish(msgConfig)

            # Elevating
            rospy.loginfo("Elevating")
            msgElev.ElevUp = True
            msgElev.ElevDown = False
            pubElev.publish(msgElev)

            while not currentPlatformUp:
                rospy.sleep(0.1)

            msgElev.ElevUp = False
            msgElev.ElevDown = False
            pubElev.publish(msgElev)

            rospy.loginfo("Pallet taken")
            rospy.sleep(5)

            # Lowering
            rospy.loginfo("Lowering")
            msgElev.ElevUp = False
            msgElev.ElevDown = True
            pubElev.publish(msgElev)
            while not currentPlatformDown:
                rospy.sleep(0.1)

            msgElev.ElevUp = False
            msgElev.ElevDown = False
            pubElev.publish(msgElev)

            rospy.loginfo("Pallet left")
            rospy.sleep(5)

    msgConfig.EnableMovement = False
    msgConfig.EnableElevation = False
    pubConfig.publish(msgConfig)
    msgElev.ElevUp = False
    msgElev.ElevDown = False
    pubElev.publish(msgElev)

    if not currentLocated:
        rospy.loginfo("AGV not located")

    if not currentArmed:
        rospy.loginfo("AGV not armed")

    if not currentAuto:
        rospy.loginfo("AGV in manual mode")

    if not rospy.is_shutdown() and \
            currentLocated and currentArmed and currentAuto:
        rospy.loginfo("Action finished")


if __name__ == "__main__":
    main()
