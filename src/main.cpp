#include <iostream>
#include <fstream>
#include <cstring>
#include <math.h>
#include <unistd.h>
#include <GLFW/glfw3.h>


struct GamepadInput{
    /*
    This structure is used to link the input required and the command to be executed
    */
    int axisIndexes[4];
    int axisCount=0;
    float axisTargets[4];//The threshold where the axis is considered active
    int buttonIndexes[4];
    int buttonCount=0;
    char command[2][64];
    double cooldown=0,originalcooldown=0;

};

void AnalyseInputWord(char* word,int wordSize,GamepadInput* decodeTo){
    /*
    This function takes the "word" that lists the inputs required to execute the command.
    It then updates the GamePadInput* structure accordingly.
    The different "symbols" (two letters that represent an input) are separated by '+'s.
    */
    char inputList[8][4];//The list of separated symbols
    int wordSizes[8];//The list of the size of separated symbols
    int wordLoop=0,characterInWordLoop=0;

    for(int characterLoop=0;characterLoop<wordSize;characterLoop++){

        if(word[characterLoop]!='+' && word[characterLoop]!='\0'){//If the character is not a separator nor the end of the word
            inputList[wordLoop][characterInWordLoop]=word[characterLoop];
            characterInWordLoop++;
        }

        else{
            wordSizes[wordLoop]=characterInWordLoop;
            wordLoop++;
            characterInWordLoop=0;
        }
    }

    int wordCount=wordLoop;
    for(int wordLoop=0;wordLoop<=wordCount;wordLoop++){//Iterating through the symbols to "translate" them to their indexes in the GLFW gamepad state structure

        if(strcmp(inputList[wordLoop],"LU")==0){//Left Joystick Up
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_LEFT_Y;
            decodeTo->axisTargets[decodeTo->axisCount]=-0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"LD")==0){//Left Joystick Down
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_LEFT_Y;
            decodeTo->axisTargets[decodeTo->axisCount]=0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"LR")==0){//Left Joystick Right
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_LEFT_X;
            decodeTo->axisTargets[decodeTo->axisCount]=0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"LL")==0){//Left Joystick Left
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_LEFT_X;
            decodeTo->axisTargets[decodeTo->axisCount]=-0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"RU")==0){//Right Joystick Up
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_RIGHT_Y;
            decodeTo->axisTargets[decodeTo->axisCount]=-0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"RD")==0){//Right Joystick Down
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_RIGHT_Y;
            decodeTo->axisTargets[decodeTo->axisCount]=0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"RR")==0){//Right Joystick Right
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_RIGHT_X;
            decodeTo->axisTargets[decodeTo->axisCount]=0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"RL")==0){//Right Joystick Left
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_RIGHT_X;
            decodeTo->axisTargets[decodeTo->axisCount]=-0.4f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"ST")==0){//Start
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_START;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"SE")==0){//Select
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_BACK;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"HO")==0){//Home
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_GUIDE;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"A")==0){//Button A
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_A;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"B")==0){//Button B
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_B;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"X")==0){//Button X
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_X;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"Y")==0){//Button Y
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_Y;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"LB")==0){//Left Bumper
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_LEFT_BUMPER;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"RB")==0){//Right Bumper
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"DU")==0){//D-Pad Up
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_DPAD_UP;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"DD")==0){//D-Pad Down
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_DPAD_DOWN;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"DL")==0){//D-Pad Left
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_DPAD_LEFT;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"DR")==0){//D-Pad Right
            decodeTo->buttonIndexes[decodeTo->buttonCount]=GLFW_GAMEPAD_BUTTON_DPAD_RIGHT;
            decodeTo->buttonCount++;
        }

        else if(strcmp(inputList[wordLoop],"RT")==0){//Right Trigger
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_LEFT_TRIGGER;
            decodeTo->axisTargets[decodeTo->axisCount]=0.6f;
            decodeTo->axisCount++;
        }

        else if(strcmp(inputList[wordLoop],"LT")==0){//Left Trigger
            decodeTo->axisIndexes[decodeTo->axisCount]=GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER;
            decodeTo->axisTargets[decodeTo->axisCount]=0.6f;
            decodeTo->axisCount++;
        }

    }

}

bool CheckGamepadEvent(GamepadInput* event,GLFWgamepadstate state,double delta=1.0f){

    if(event->cooldown<=0){//If the cooldown is done

        if(event->buttonCount>0){//If there are any buttons that triggers that command

            for(int loop=0;loop<event->buttonCount;loop++){

                if(!(state.buttons[event->buttonIndexes[loop]])){//If one of the required buttons is not pressed
                    return false;
                }

            }

        }
        if(event->axisCount>0){//If there is any axis that triggers that command

            for(int loop=0;loop<event->axisCount;loop++){

                if(event->axisTargets[loop]>=0.0f){
                    
                    if(state.axes[event->axisIndexes[loop]]<event->axisTargets[loop]){//If one of the required axis has not reached threshold (When threshold is positive)
                        return false;
                    }

                }
                else{

                    if(state.axes[event->axisIndexes[loop]]>event->axisTargets[loop]){//If one of the required axis has not reached threshold (When threshold is negative)
                        return false;
                    }

                }

            }

        }

        event->cooldown=event->originalcooldown;//Refill cooldown
        return true;
    }
    else{
        event->cooldown-=delta*1000;//Remove elapsed time from cooldown
        return false;
    }
}

int main(int argc,char** argv){

    int joystickPort=GLFW_JOYSTICK_1;
    char* configFilePath="config/mappings.txt";

    //Command line arguments
    if(argc>1)joystickPort=static_cast<int>(argv[1][0])-48;//Argument n°1 : controller port
    if(argc>2)configFilePath=argv[2];//Argument n°2 : mappings file path
    std::cout<<"Controller port : "<<joystickPort<<std::endl;

    glfwInit();//GLFW handling
    glfwWindowHint(GLFW_RESIZABLE,GLFW_FALSE);
    GLFWwindow* window=glfwCreateWindow(300,10,"ControllerCmder",NULL,NULL);

    //Close if no controller is in the port
    if(!glfwJoystickPresent(joystickPort))glfwSetWindowShouldClose(window,true);

    //Mappings file reading handling
    std::ifstream file;
    std::string line;
    file.open(configFilePath);
    GamepadInput GInputList[64];
    int lineCount=0;

    while(getline(file,line)){

        int characterLoop=0,wordLoop=0,charInWordLoop=0;
        char wordList[16][64];//The list of "words"
        int wordSizes[16];//The list of the sizes of the "words" 

        for(int characterLoop=0;characterLoop<line.size();characterLoop++){//Reading the lines, separating the "words" (separated by spaces)

            if(line[characterLoop]!=' '){//If the letter isn't a separator
                wordList[wordLoop][charInWordLoop]=line[characterLoop];
                charInWordLoop++;
            }

            else{
                wordSizes[wordLoop]=charInWordLoop;
                wordLoop++;
                charInWordLoop=0;
            }
        }

        wordSizes[wordLoop]=charInWordLoop-1;

        if(strcmp(wordList[0],"g")==0){//All the lines not starting with g are not taken in line ;-D

            AnalyseInputWord(wordList[1],wordSizes[1],&GInputList[lineCount]);//Setting the inputs right
            double cooldown=0;

            for(int loop=0;loop<wordSizes[2];loop++){//Setting the command right
                GInputList[lineCount].command[0][loop]=wordList[2][loop];
            }

            for(int loop=0;loop<=wordSizes[3];loop++){//Setting the cooldown right
                cooldown+=(static_cast<int>(wordList[3][loop])-48)*pow(10,wordSizes[3]-loop);
            }

            GInputList[lineCount].originalcooldown=cooldown;

            //Reporting to user
            std::cout<<lineCount+1<<"th line : "<<"axis count : "<<GInputList[lineCount].axisCount<<" button count : "<<GInputList[lineCount].buttonCount<<" Command : "<<GInputList[lineCount].command[0]<<" Cooldown  : "<<cooldown<<std::endl;
        }

        lineCount++;
    }

    //Runtime variables
    GLFWgamepadstate state;
    glfwGetGamepadState(joystickPort,&state);
    double time=glfwGetTime(),oldTime=glfwGetTime(),delta=0.0;

    //Main loop
    while(!glfwWindowShouldClose(window)){

        oldTime=time;
        time=glfwGetTime();
        delta=time-oldTime;
        glfwGetGamepadState(joystickPort,&state);

        for(int loop=0;loop<lineCount;loop++){

            if(CheckGamepadEvent(&GInputList[loop],state,delta)){
                popen(GInputList[loop].command[0],"r");
            }

        }

        glfwPollEvents();//Refresh the event pile
    }

    return 0;
}
