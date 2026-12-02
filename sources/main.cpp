#include "App.h"

using Microsoft::WRL::ComPtr;

int main(){
    App app;
    if(app.InitWindow()){
     
        while(app.Run()){
            Sleep(100);
        }   
    }
    printf("Window destroyed\n");
    return 0;
}

