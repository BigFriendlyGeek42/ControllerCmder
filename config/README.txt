## Mappings

The config.txt is the file where ControllerCmder goes to match the events to the commands.
Here is the syntax : g <the abbreviations of the buttons you want to trigger the command, if there are multiple buttons, separate the abbreviations with a +> <your command> <cooldown in ms>

The list of buttons : 
- ST : Start
- SE : Select
- LU : Left Joystick, Up
- LD : Left Joystick, Down
- LR : Left Joystick, Right
- LL : Left Joystick, Left
- RU : Right Joystick, Up
- RD : Right Joystick, Down
- RR : Right Joystick, Right
- RL : Right Joystick, Left
- HO : Home
- A : Button A
- B : Button B
- X : Button X
- Y : Button Y
- LT : Left Trigger
- RT : Right Trigger
- LB : Left Bumper
- RB : Right Bumper
- DU : Dpad, Up
- DD : Dpad, Down
- DL : Dpad, Left
- DR : Dpad, Right

Example : g ST+SE+RT+LT /sbin/poweroff 400
This will poweroff your computer when Start, Select, the Right and Left Trigger are pressed.
