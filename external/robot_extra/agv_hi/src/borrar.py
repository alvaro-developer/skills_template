#! /usr/bin/env python3
import rospy
import sys

def main(first,second):
    print(first)
    print(second)
    print("Ejecutando")
    rospy.init_node("test_args", anonymous=True)
    rospy.spin()

if __name__ == "__main__":
    main("ejecutando",sys.argv[2])