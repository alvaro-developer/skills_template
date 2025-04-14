#!/usr/bin/env python
import rospy
from camera_custom_panel_msgs.msg import PinStatus
import Jetson.GPIO as GPIO

class ButtonPublisher:
    def __init__(self):
        rospy.init_node('pin_status_node', anonymous=True)
        self.publisher = rospy.Publisher('pin_status', PinStatus, queue_size=10)
        self.rate = rospy.Rate(1)

        self.BUTTON_PINS = [18]

        GPIO.setmode(GPIO.BCM)
        for pin in self.BUTTON_PINS:
            GPIO.setup(pin, GPIO.IN, pull_up_down=GPIO.PUD_UP)

    def check_buttons(self):
        while not rospy.is_shutdown():
            msg = PinStatus()
            msg.pin = [str(pin) for pin in self.BUTTON_PINS]
            msg.status = [GPIO.input(pin) == GPIO.LOW for pin in self.BUTTON_PINS]
            self.publisher.publish(msg)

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
