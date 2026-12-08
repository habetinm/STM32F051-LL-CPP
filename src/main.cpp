#include "stm32f0xx.h"
#include "Timer.hpp"
#include "Led.hpp"
#include "Button.hpp"
#include "Uart.hpp"
#include "Delay.hpp"
#include "Scheduler.hpp"
#include "Test.hpp"


int main(void) {
    Timer* timer = 0;
    Timer* timer2 = 0;
    Timer* timer3 = 0;
    Timer* timer4 = 0;
    Timer* timer5 = 0;
    Timer* timer6 = 0;
    Led3 led3;
    Led4 led4;
    UserButton button;
    UART_1 uart(115200);
    Test test1(0), test2(1), test3(2), test4(3), test5(4), test6(5), test7(6), test8(7), test9(8), test10(9);

    Scheduler::GetInstance();
    Delay* delay = DelayPool::GetInstance().Get();
    Delay* delay2 = DelayPool::GetInstance().Get();

    timer = Timers::GetInstance().Get();
    timer->Init();
    timer->Set(1000, &led3, Led3::Callback);
    timer->Start();

    timer2 = Timers::GetInstance().Get();
    timer2->Init();
    timer2->Set(50, &led4, Led4::Callback);
    timer2->Start();

    timer3 = Timers::GetInstance().Get();
    timer3->Init();
    timer3->Set(2100, &led3, Led3::Callback);
    timer3->Start();

    timer4 = Timers::GetInstance().Get();
    timer4->Init();
    timer4->Set(2200, &led3, Led3::Callback);
    timer4->Start();

    timer5 = Timers::GetInstance().Get();
    timer5->Init();
    timer5->Set(2300, &led3, Led3::Callback);
    timer5->Start();

    timer6 = Timers::GetInstance().Get();
    timer6->Init();
    timer6->Set(2400, &led3, Led3::Callback);
    timer6->Start();

    uart.WriteLine("Start");

    Scheduler::GetInstance().RegisterTask(&button, &UserButton::Loop, 254);
RegisterTask(&button, [](void* context) { UserButton* button = static_cast<UserButton*>(context); button->Loop(); }, 254);

    Scheduler::GetInstance().RegisterTask(&Timers::GetInstance(), &Timers::Loop, 0);
    Scheduler::GetInstance().RegisterTask(&DelayPool::GetInstance(), &DelayPool::Loop, 0);

    Scheduler::GetInstance().RegisterTask(&test1, &Test::Loop, test1.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test2, &Test::Loop, test2.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test3, &Test::Loop, test3.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test4, &Test::Loop, test4.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test5, &Test::Loop, test5.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test6, &Test::Loop, test6.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test7, &Test::Loop, test7.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test8, &Test::Loop, test8.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test9, &Test::Loop, test9.GetOwnPriority());
    Scheduler::GetInstance().RegisterTask(&test10, &Test::Loop, test10.GetOwnPriority());

    Scheduler::GetInstance().Suspend(&button);
    Scheduler::GetInstance().SetPriority(&button, 1);
    Scheduler::GetInstance().Resume(&button);

    while (1) {
        Scheduler::GetInstance().Schedule();

        if (delay->Delay_ms(500)) {
            led4.Toggle();
        }
          
        if (!button.IsPressed()) {
            timer2->Pause();
        } else {
            timer2->Resume();
        }

        if (delay2->Delay_ms(200)) {
            led3.Toggle();
        }
    }
}
// 321730792/0300
