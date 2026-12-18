#include<stdio.h>
#include<string.h>
int main(void)
{
    int led_state = 0;
    int running = 1;
    char command [20];
    fgets(command, sizeof(command), stdin);


    printf("command controller started \n");
    printf("Initial LED state : OFF \n");

    while(running)
    {
        printf (" \nEnter command of choice : \n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character from command
        printf("DEBUG: [%s]\n", command);
        printf("DEBUG: Comparison result = %d\n",
         strcmp(command, "LED_ON"));
    if (strcmp(command, "LED_ON") == 0)
    {
      led_state = 1;
       printf("LED switched ON\n");
    }
    else if (strcmp(command, "LED_OFF") == 0)
    {
        led_state = 0;
        printf("LED switched OFF\n");
    }
else if (strcmp(command, "LED_STATUS") == 0)
    {
        printf("Current LED  STATUS: %s\n", led_state ? "ON" : "OFF");
    }
    else if (strcmp(command, "EXIT") == 0)
    {
        running = 0;
        printf("Exiting command controller \n");
    }
    else if (strcmp(command, "HELP") == 0)
    { 
        printf("Available commands: \n");
        printf("LED_ON - Turn the LED ON\n");
        printf("LED_OFF - Turn the LED OFF\n");
        printf("LED_STATUS - Get the current status of the LED\n");
        printf("EXIT - Exit the command controller\n");
        printf("HELP - Show this help message\n");
    }
    else
    {
        printf("Invalid command. Type 'HELP' for a list of available commands.\n");
    }
     printf("command received  %s \n", command);
    }
    return 0;
}