#include <stdlib.h>
#include <stdio.h>
#include <sys/time.h>
#include <termios.h>
#include <unistd.h>
#include <wiringPi.h>
#include <softPwm.h>
#include <stdbool.h>

#define makerobo_Buzzer 24
#define INFRARED_SENSOR 5

#define GPIO20 20
#define GPIO21 21
#define GPIO27 27
#define GPIO22 22

#define pwmr 13
#define pwml 19

bool kbhit() {
    struct timeval tv;
    fd_set fds;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(0, &fds);
    select(1, &fds, NULL, NULL, &tv);
    return FD_ISSET(0, &fds);
}

void setup() {
    wiringPiSetupGpio();
    pinMode(GPIO20, OUTPUT);
    pinMode(GPIO21, OUTPUT);
    pinMode(GPIO27, OUTPUT);
    pinMode(GPIO22, OUTPUT);
    pinMode(pwml, PWM_OUTPUT);
    pinMode(pwmr, PWM_OUTPUT);
    softPwmCreate(pwml, 0, 1023);
    softPwmCreate(pwmr, 0, 1023);
    pinMode(makerobo_Buzzer, OUTPUT);
    pinMode(INFRARED_SENSOR, INPUT); //Added
    digitalWrite(makerobo_Buzzer, LOW);
    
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
    digitalWrite(makerobo_Buzzer, LOW);
}

void Human_movement_detection_mode() {
    printf("\033[2J\033[1;1H");
    printf("Human movement detection mode activated\n");
    printf("w: Move forward\n");
    printf("q: Stop\n");
    printf("o: Exit\n");
    unsigned char lastch = ' ', curch = ' ';
    while (1) {
        curch = getchar();
        if (curch == 'w' && lastch != 'w') {
            forward();
            while (1)
            {
                if (kbhit())
                {
                    curch = getchar();
                    if (curch == 'q') { stop(); break; }
                    else if (curch == 'o') { stop(); return; }
                }
                int movement = digitalRead(INFRARED_SENSOR);
                if (movement == 0) {
                    digitalWrite(makerobo_Buzzer, HIGH);
                    backward();
                    delay(1000);
                    turnRight();
                    delay(1000);
                    forward();
                }
                else {
                    digitalWrite(makerobo_Buzzer, LOW);
                }
                delay(100);
            }
        }
        else if (curch == 'q') { stop(); }
        else if (curch == 'o') { stop(); return; }
        lastch = curch;
    }
}

int main() {
    setup();
    Human_movement_detection_mode();
    return 0;
}
