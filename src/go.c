#include <wiringPi.h>
#include <stdio.h>
#include <wiringPiI2C.h>
#include <stdlib.h>
#include <softPwm.h>

#define GPIO20 20
#define GPIO21 21
#define GPIO27 27
#define GPIO22 22

#define pwmr 13
#define pwml 19

#define PWM_RANGE 1024 



void setup() {
    // Initialize the device
    wiringPiSetupGpio();
    pinMode(GPIO20, OUTPUT);
    pinMode(GPIO21, OUTPUT);
    pinMode(GPIO27, OUTPUT);
    pinMode(GPIO22, OUTPUT);

    pinMode(pwml, OUTPUT);
    pinMode(pwmr, OUTPUT);

    softPwmCreate(pwml, 0, PWM_RANGE);
    softPwmCreate(pwmr, 0, PWM_RANGE);

}
void forward() {
    digitalWrite(GPIO20, HIGH);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, HIGH);
    digitalWrite(GPIO22, LOW);
    softPwmWrite(pwml, 512);
    softPwmWrite(pwmr, 512);
}

void backward() {
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, HIGH);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, HIGH);
    softPwmWrite(pwml, 512);
    softPwmWrite(pwmr, 512);
}
void turnLeft() {
    digitalWrite(GPIO20, HIGH);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, HIGH);
    softPwmWrite(pwml, 512);
    softPwmWrite(pwmr, 512);
}
void turnRight() {
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, HIGH);
    digitalWrite(GPIO27, HIGH);
    digitalWrite(GPIO22, LOW);
    softPwmWrite(pwml, 512);
    softPwmWrite(pwmr, 512);

}
void stop() {
    softPwmWrite(pwml, 0);
    softPwmWrite(pwmr, 0);
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, LOW);
}
int main() {
    setup();
    char command;

    printf("Enter command (w/a/s/d/q for exit): ");
    
    while (scanf(" %c", &command) != EOF) {
        switch (command) {
            case 'w':
                forward();
                break;
            case 's':
                backward();
                break;
            case 'a':
                turnLeft();
                break;
            case 'd':
                turnRight();
                break;
            case 'q':
                stop();
                break;
            default:
                printf("Invalid command\n");
        }
        printf("Enter command (w/a/s/d/q/t/other for exit): ");
    }
    
    return 0;
}
