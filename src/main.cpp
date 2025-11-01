/*
 * In the case of M5stickC & noetic-devel, the class reference destination is incorrect.
 * The follwing line is important. (It's fine in the case of M5stickC & melodic-devel.)
 * cf.) In melodic-devel, the following changese commit have already been merged,
 * but in noetic-devel, they have not been merged yet.
 * melodic-devel: https://github.com/ros-drivers/rosserial/blob/melodic-devel/rosserial_arduino/src/ros_lib/ros.h
 * noetic-devel: https://github.com/ros-drivers/rosserial/blob/c169ae2173dcfda7cee567d64beae45198459400/rosserial_arduino/src/ros_lib/ros.h#L40
 */
#define ESP_SERIAL
#include <ros.h>
#include <M5Unified.h>
#include <std_msgs/String.h>

ros::NodeHandle_<ArduinoHardware> nh;

std_msgs::String str_msg;
ros::Publisher hello_pub("hello_world", &str_msg);

char hello_buffer[50];
int counter = 0;

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  M5.Display.setTextSize(2);
  M5.Display.println("Hello World");
  M5.Display.println("Counter");

  nh.getHardware()->setBaud(57600);
  nh.initNode();
  nh.advertise(hello_pub);
}

void loop() {
  snprintf(hello_buffer, sizeof(hello_buffer), "hello world %d", counter);

  M5.Display.fillScreen(BLACK);
  M5.Display.setCursor(0, 0);
  M5.Display.println("Hello World");
  M5.Display.println(counter);

  str_msg.data = hello_buffer;
  hello_pub.publish(&str_msg);

  nh.spinOnce();

  counter++;
  delay(1000);
}
