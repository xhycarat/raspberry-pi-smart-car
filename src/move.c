#include "include.h"
int stop_flag = 0;
void setup() {
    wiringPiSetupGpio(); 
    pinMode(GPIO20, OUTPUT);
    pinMode(GPIO21, OUTPUT);
    pinMode(GPIO27, OUTPUT);
    pinMode(GPIO22, OUTPUT);

    pinMode(MOTOR_AP, PWM_OUTPUT);
    pinMode(MOTOR_BP, PWM_OUTPUT);
    pinMode(MOTOR_CP, PWM_OUTPUT);
    pinMode(MOTOR_DP, PWM_OUTPUT);
    
    pwmWrite(MOTOR_AP, 0);
    pwmWrite(MOTOR_BP, 0);
    pwmWrite(MOTOR_CP, 0);
    pwmWrite(MOTOR_DP, 0);
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, LOW);
    int fd = wiringPiI2CSetup(0x78);
    if (fd < 0) {
        printf("Error setting up I2C device\n");
        // handle error accordingly
        exit(1);
    }
}
void forward() {
    digitalWrite(GPIO20, HIGH);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, HIGH);
    digitalWrite(GPIO22, LOW);
    pwmWrite(MOTOR_AP, 512);
    pwmWrite(MOTOR_BP, 512);
    pwmWrite(MOTOR_CP, 512);
    pwmWrite(MOTOR_DP, 512);
}

void backward() {
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, HIGH);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, HIGH);
    pwmWrite(MOTOR_AP, 512);
    pwmWrite(MOTOR_BP, 512);
    pwmWrite(MOTOR_CP, 512);
    pwmWrite(MOTOR_DP, 512);
}

void turnRight() {
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, HIGH);
    digitalWrite(GPIO27, HIGH);
    digitalWrite(GPIO22, LOW);
    pwmWrite(MOTOR_AP, 512);
    pwmWrite(MOTOR_BP, 512);
    pwmWrite(MOTOR_CP, 512);
    pwmWrite(MOTOR_DP, 512);
    
}

void turnLeft() {
    digitalWrite(GPIO20, HIGH);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, HIGH);
    pwmWrite(MOTOR_AP, 512);
    pwmWrite(MOTOR_BP, 512);
    pwmWrite(MOTOR_CP, 512);
    pwmWrite(MOTOR_DP, 512);
}
void stop(){
    pwmWrite(MOTOR_AP, 0);
    pwmWrite(MOTOR_BP, 0);
    pwmWrite(MOTOR_CP, 0);
    pwmWrite(MOTOR_DP, 0);
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, LOW);
}
void readLineSensors(int fd, int* sensorValues) {
    int result;

    result = wiringPiI2CRead(fd);
    if (result < 0) {
        printf("Error reading I2C device\n");
        return;
    }
    sensorValues[LEFT_EDGE] = (result & 0x01) > 0;
    sensorValues[LEFT]      = (result & 0x02) > 0;
    sensorValues[RIGHT]     = (result & 0x04) > 0;
    sensorValues[RIGHT_EDGE] = (result & 0x08) > 0;
 
}
void lineTrace(int fd) {
    int sensorValues[4];
    while (1) {
        if (start_flag == 1) {  
           break;
        }
        delay(5);  
    }
    while (1) {
        readLineSensors(fd, sensorValues); 
        if (stop_flag == 1) {  
           break;
        }
        if (sensorValues[LEFT_EDGE]) {
           turnLeft(); delay(5); continue;
        }
        if (sensorValues[RIGHT_EDGE]) {
           turnRight(); delay(5); continue;
        }

        if (sensorValues[LEFT] && !sensorValues[RIGHT]) {
           turnLeft(); delay(5); continue;
        }

        if (!sensorValues[LEFT] && sensorValues[RIGHT]) {
           turnRight(); delay(5); continue;
        }

        if ((sensorValues[LEFT] && sensorValues[RIGHT]) || (!sensorValues[LEFT] && !sensorValues[RIGHT])) {
           forward(); delay(5); continue;
        }
        delay(5);
    }
    stop(); 
    pthread_exit(NULL);
}
void* keyboardListener(void* unused) {
    char c;
    while ((c = getchar()) != 'q') {
        // Wait for 'q' to be pressed//
    }
    stop_flag = 1; 
}

