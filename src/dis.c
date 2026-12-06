#include <termios.h>
#include <unistd.h>
#include <wiringPi.h>
#include <stdlib.h>
#include <softPwm.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/time.h>

#define makerobo_Buzzer 24

#define GPIO20 20
#define GPIO21 21
#define GPIO27 27
#define GPIO22 22

#define pwmr 13
#define pwml 19

#define makerobo_Trig 26
#define makerobo_Echo 16

bool kbhit()  
{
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
void stop() {
    softPwmWrite(pwml, 0);
    softPwmWrite(pwmr, 0);
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, LOW);
}
float ur_disMeasure() {
	struct timeval ur_tv1;
	struct timeval ur_tv2;
	long ur_time1, ur_time2;
	float ur_dis;
	digitalWrite(makerobo_Trig, LOW);
	delayMicroseconds(2);
	digitalWrite(makerobo_Trig, HIGH);
	delayMicroseconds(10);
	digitalWrite(makerobo_Trig, LOW);
	while(!(digitalRead(makerobo_Echo) == 1));
	gettimeofday(&ur_tv1, NULL);
	while(!(digitalRead(makerobo_Echo) == 0));
	gettimeofday(&ur_tv2, NULL);
	ur_time1 = ur_tv1.tv_sec * 1000000 + ur_tv1.tv_usec;
	ur_time2 = ur_tv2.tv_sec * 1000000 + ur_tv2.tv_usec;
	ur_dis = (float)(ur_time2 - ur_time1) / 1000000 * 34000 / 2;
    printf("Distance = %0.2f cm\n", ur_dis);
	return ur_dis;
}

void distance_init() {
	pinMode(makerobo_Echo, INPUT);
	pinMode(makerobo_Trig, OUTPUT);
}

void Ultrasonic_obstacle_avoidance_mode() {
    printf("\033[2J\033[1;1H");
    printf("Ultrasonic obstacle avoidance mode\n");
    printf("w: Move forward\n");
    printf("q: Stop\n");
    printf("o: Exit\n");
    unsigned char lastch = ' ', curch = ' ';
    while (1)
    {
        curch = getchar();
        if (curch == 'w' && lastch != 'w') {
            forward();
            unsigned long long presec = 0;
            float predis = 0;
            while (1)
            {
                if (kbhit())
                {
                    curch = getchar();
                    if (curch == 'q') { stop(); break; }
                    else if (curch == 'o') { stop(); return; }
                }
                float dis = ur_disMeasure();
                struct timeval tv;
                gettimeofday(&tv, NULL);
                unsigned long long sec = (unsigned long long)(tv.tv_sec) * 1000 + (unsigned long long)(tv.tv_usec) / 1000;
                if (sec - presec > 1500) presec = sec, predis = dis;
                if (dis < 30) { 
                    digitalWrite(makerobo_Buzzer, HIGH);
                    backward();
                    delay(1000);
                    turnLeft();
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
    distance_init();

    Ultrasonic_obstacle_avoidance_mode();

    return 0;
}
