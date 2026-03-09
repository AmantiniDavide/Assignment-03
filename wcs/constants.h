#ifndef CONSTANTS_H
#define CONSTANTS_H

// Pin definitions
#define SERVO_PIN           9
#define POTENTIOMETER_PIN   A0
#define BUTTON_PIN          2
#define LCD_COLS            16
#define LCD_ROWS            2

// Serial comm
#define SERIAL_BAUD         9600

// Task periods (ms)
#define COMM_TASK_PERIOD    100
#define LOGIC_TASK_PERIOD   100
#define DISPLAY_TASK_PERIOD 200
#define VALVE_TASK_PERIOD   50
#define MANUAL_TASK_PERIOD  100

// Servo: 0% = 0°, 100% = 90°
#define SERVO_MIN_ANGLE     0
#define SERVO_MAX_ANGLE     90

// Debounce
#define DEBOUNCE_TIME       50

// Serial message prefixes
#define MSG_VALVE_SET       "VS:"   // CUS->WCS: set valve %
#define MSG_MODE_SET        "MS:"   // CUS->WCS: set mode (AUTO/MANUAL)
#define MSG_VALVE_REPORT    "VR:"   // WCS->CUS: current valve %
#define MSG_MODE_REPORT     "MR:"   // WCS->CUS: current mode
#define MSG_BUTTON_PRESS    "BP"    // WCS->CUS: button pressed

#endif
