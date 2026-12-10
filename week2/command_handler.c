
#include <stdio.h>
#include <string.h>

// Function 1
void led_on(void)
{
    printf("LED is ON\n");
}

// Function 2
void led_off(void)
{
    printf("LED is OFF\n");
}

// Function 3
void show_status(void)
{
    printf("System status: RUNNING\n");
}

// Function 4
void show_help(void)
{
    printf("Available commands:\n");
    printf("led_on\n");
    printf("led_off\n");
    printf("status\n");
    printf("help\n");
}

// Structure containing command and function pointer
typedef struct
{
    const char *name;
    void (*function)(void);

} Command;

// Command table
Command commands[] =
{
    {"led_on", led_on},
    {"led_off", led_off},
    {"status", show_status},
    {"help", show_help}
};

// Calculate number of commands
#define COMMAND_COUNT \
    (sizeof(commands) / sizeof(commands[0]))

// Command handler
void handle_command(const char *input)
{
    for (int i = 0; i < COMMAND_COUNT; i++)
    {
        if (strcmp(input, commands[i].name) == 0)
        {
            commands[i].function();
            return;
        }
    }

    printf("Unknown command: %s\n", input);
}

int main(void)
{
    char input[50];

    printf("===== COMMAND HANDLER =====\n");
    printf("Type help to see commands.\n");

    while (1)
    {
        printf("\nEnter command: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            break;
        }

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        // Exit command
        if (strcmp(input, "exit") == 0)
        {
            printf("Program stopped.\n");
            break;
        }

        // Call command handler
        handle_command(input);
    }

    return 0;
}

