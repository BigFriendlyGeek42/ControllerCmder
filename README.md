## About ControllerCmder
This project is a Linux x86_64 program, made in C++, with CMake and GLFW, that can run commands when specific input from a controller is received.
The commands to run and the inputs that triggers them are in the mappings.txt file, in the /config directory.
I don't plan on updating it or anything, but if you experience a breaking bug, feel free to report it, I will try to fix it.
A Linux binary for x86_64 is already in /bin.
I hope it can be useful for some people out there !

## Use ControllerCmder
I advise to open the root of the project in a terminal, and then, type `./bin/main` to run the project.
You can give ControllerCmder two arguments : the port of the controller that will run the commands (by default, 0), and a custom path for the mappings file (by default, config/mappings.txt).
Example : `./bin/main 1 ../MyConfig.txt` if you want to run it for the second controller, with a config named MyConfig.txt, in the parent directory.
The mappings file is the file that links the input of the controller and the commands that it should run when that input is received, there is more information about it in config/README.txt.
You should not run the executable from your file browser, since you will not be able to give its arguments to it, then, and that the default arguments are made to work when running from the root of the project.
A Linux binary for x86_64 is already in /bin.

## Building
You can build ControllerCmder for Linux, x86_64, with CMake, by opening a terminal in the root of the project, and typing `cmake .`, and then, `cmake --build .`.
You can try and build it for other platforms, everything I used is multi-platform (Mac, Windows and Linux), but don't forget to recompile glfw for your system first, and replace the version in /lib with your own build.

PS : No AI was used to create this program.
