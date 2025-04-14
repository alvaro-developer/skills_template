#!/usr/bin/env python
import rospy
from camera_custom_panel_msgs.msg import PinStatus
from std_msgs.msg import Bool
from std_msgs.msg import Bool, Int16
import Jetson.GPIO as GPIO

class ButtonPublisher:
    def __init__(self):
        rospy.init_node('action_robot_feria_barcelona', anonymous=True)
        self.publisher = rospy.Publisher('/gp7/modes', Int16, queue_size=10)
        self.rate = rospy.Rate(1)

        self.BUTTON_PINS = [25,24,17,23]
        self.ACTIONS_PINS = [1,2,3,4]

        GPIO.setmode(GPIO.BCM)
        for pin in self.BUTTON_PINS:
            GPIO.setup(pin, GPIO.IN, pull_up_down=GPIO.PUD_UP)

    def check_buttons(self):
        last_pressed_button = None

        while not rospy.is_shutdown():
            # Print initial pin states
            for pin in self.BUTTON_PINS:
                state = "LOW" if GPIO.input(pin) == GPIO.LOW else "HIGH"
                rospy.loginfo(f"Pin {pin}: {state}")
            print("Pins".center(50, '*'))

            pressed_button = None
            # Check if any button is pressed
            for i, pin in enumerate(self.BUTTON_PINS):
                if GPIO.input(pin) == GPIO.LOW:  # Button is pressed
                    pressed_button = i
                    break  # Find the first pressed button
            # If a button is pressed and it's different from the last one
            if pressed_button is not None and pressed_button != last_pressed_button:
                rospy.sleep(1)
                rospy.logwarn(f"Button {self.BUTTON_PINS[pressed_button]} pressed")
                int16_msg = Int16()
                int16_msg.data = self.ACTIONS_PINS[pressed_button]
                self.publisher.publish(int16_msg)
                rospy.logwarn(f"Published mode {self.ACTIONS_PINS[pressed_button]}")
                last_pressed_button = pressed_button
            # If no button is pressed, reset the last pressed button
            if pressed_button is None:
                last_pressed_button = None

            self.rate.sleep()

    def cleanup(self):
        GPIO.cleanup()

if __name__ == '__main__':
    node = ButtonPublisher()
    try:
        node.check_buttons()
    except rospy.ROSInterruptException:
        rospy.loginfo('Saliendo..')
    finally:
        node.cleanup()
