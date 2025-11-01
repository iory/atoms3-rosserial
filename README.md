# Atom s3 rosserial

## Install
```
pip install platformio
```

## Upload to Atoms3

```
pio run -t upload
```

## Launch

```
roscore
```

```
rosrun rosserial_python serial_node.py _port:=/dev/ttyACM0 _baud:=57600
```