#include <termios.h>
#include <unistd.h>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include <stdlib.h>
#include <softPwm.h>
#include <stdbool.h>

#define GPIO20 20
#define GPIO21 21
#define GPIO27 27
#define GPIO22 22

#define pwmr 13
#define pwml 19

#define PWM_RANGE 1024 

int fd;  
double err;  
double err_sum ;  
double err_diff ;  
double last_err ;  
double base = 512;  
int s1,s2,s3,s4;

void init() {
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

    fd = wiringPiI2CSetup(0x78);
}
void stop() {
    softPwmWrite(pwml, 0);
    softPwmWrite(pwmr, 0);
    digitalWrite(GPIO20, LOW);
    digitalWrite(GPIO21, LOW);
    digitalWrite(GPIO27, LOW);
    digitalWrite(GPIO22, LOW);
}
void moto_run(double left, double right) {
    if (left >= 0) {
        digitalWrite(GPIO27, HIGH);
        digitalWrite(GPIO22, LOW);
    }
    else {
        digitalWrite(GPIO27, LOW);
        digitalWrite(GPIO22, HIGH);
        left = -left;
    }
    if (right >= 0) {
        digitalWrite(GPIO20, HIGH);
        digitalWrite(GPIO21, LOW);
    }
    else {
        digitalWrite(GPIO20, LOW);
        digitalWrite(GPIO21, HIGH);
        right = -right;
    }
    softPwmWrite(pwmr, (int)right);
    softPwmWrite(pwml, (int)left);
}

void flash() {
    int data = wiringPiI2CReadReg8(fd, 1);
    s1 = data & 1;
    s2 = (data >> 1) & 1;
    s3 = (data >> 2) & 1;
    s4 = (data >> 3) & 1;
    /* your code here */
    if (s1 == 0 && s2 == 0 && s3 == 1 && s4 == 0)  //0010
        err = -0.65625;
    if (s1 == 0 && s2 == 0 && s3 == 0 && s4 == 1)  //0001
        err = -2.21875;
    if (s1 == 0 && s2 == 1 && s3 == 0 && s4 == 0)  //0100
        err = 0.65625;
    if (s1 == 1 && s2 == 0 && s3 == 0 && s4 == 0)  //1000
        err = 2.21875;
    if (s1 == 1 && s2 == 1 && s3 == 0 && s4 == 0) {   //1100 
        err = 3.375;
    }
    if (s1 == 0 && s2 == 0 && s3 == 1 && s4 == 1) { //0011&
        err = -3.375;
    }
    if (s1 == 0 && s2 == 1 && s3 == 1 && s4 == 1) { //0111
        err = -3.75;
    }
    if (s1 == 1 && s2 == 1 && s3 == 1 && s4 == 0) {
        err = 3.75;
    }
    if (s1 == 1 && s2 == 1 && s3 == 1 && s4 == 1) {
        err = 0;
    }
    
    err_sum += err;
    err_diff = err - last_err;
    last_err = err;
}

double cacu_pwm() {
    double output;
    double kp = 240, ki = 0, kd = 0;
    output = kp * err + ki * err_sum + kd * err_diff;
    return output;
}

void trace() {
    flash();

moto_run(base - cacu_pwm(), base + cacu_pwm());
}

enum mode {
    STOP,
    TRACE,
};

enum mode current_mode = STOP;

bool kbhit(void)
{
   struct timeval tv;
   fd_set fds;
   tv.tv_sec = 0;
   tv.tv_usec = 0;
   FD_ZERO(&fds);
   FD_SET(STDIN_FILENO, &fds); 
   select(STDIN_FILENO+1, &fds, NULL, NULL, &tv);
   return FD_ISSET(STDIN_FILENO, &fds);
}

void processInput() {
    if(!kbhit()) return;

    char input;
    read(STDIN_FILENO, &input, 1); 

    switch (input)
    {
        case 't': 
            current_mode = TRACE;             
            break;
        case 'q':
            current_mode = STOP;
            stop();
            break;
    }
}

int main(void) {
    init();

    while (1) {
        processInput();

        switch (current_mode) {
            case STOP:
                // do nothing
                break;
            case TRACE:
                trace();
                break;
        }
                
        delay(10);
    }

    return 0;
}
