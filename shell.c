#include "shell.h"
#include "fb.h"
#include "keyboard.h"
#include "serial.h"
#include "snake.h"
#include "notepad.h"
#include "types.h"
#include "vars.h"
#include "switch.h"

#define COMMAND_BUFFER_SIZE 256

static char command_buffer[COMMAND_BUFFER_SIZE];
static unsigned int buffer_index = 0;

/** shell_clear_command:
 *  Clears the screen
 */
void shell_clear_command(void)
{
    fb_clear();
}

/** shell_help_command:
 *  Displays help information
 */
void shell_help_command(void)
{
    fb_puts("Available commands:\n");
    fb_puts("  help  - Display this help message\n");
    fb_puts("  clear - Clear the screen\n");
    fb_puts("  echo  - Echo back your text\n");
    fb_puts("  about - Display OS information\n");
    fb_puts("  play  - Play Snake game!\n");
}

/** shell_echo_command:
 *  Echoes back the command arguments
 *
 *  @param args  The arguments to echo
 */
void shell_echo_command(char **args)
{
    if (str_startswith(args[0], "4"))
    {
        char *name = args[0] + 1; // تخطي 4

        char *value = getvar(name);

        if (value)
            fb_puts(value);
        else
            fb_puts("Variable not found");

        fb_puts("\n");
    }
    else
    {
        int i = 0;
        while (args[i] != 0) {
            i++;
        }
        
        for (i = i; i > 0; i--) {
            fb_puts(args[i]);
            fb_puts(" ");
        }

        fb_puts("\n");
    }
}
/** shell_about_command:
 *  Displays information about the OS
 */
void shell_about_command(void)
{
    fb_puts("Hydra OS - Chapter 1-6 Implementation\n");
    fb_puts("A simple operating system kernel\n");
    fb_puts("Built following 'The little book about OS development'\n");
    fb_puts("Developer - MultiX\n");
    fb_puts("Developer Message - \n"
        "as a full-stack developer i always use high-level programming languages like javascript, dart, golang, and others\n"
        "\n"
        "i really want to challenge myself and go through a new journey to deal with low-level code\n"
        "it's really funny, hard, with a lot of tears tbh, but it was a really fun experience\n");
}

/** shell_play_command:
 *  Launches the Snake game
 */
void shell_play_command(void)
{
    snake_game();
    /* After game ends, redraw shell */
    fb_clear();
    fb_puts("Welcome back to Hydra OS!\n");
    fb_puts("Type 'help' for available commands.\n\n");
}

/** shell_execute_command:
 *  Executes a command
 */

void shell_execute_command_from_file(void) {}

void shell_execute_command(void)
{
    /* Null-terminate the command */
    command_buffer[buffer_index] = '\0';
    
    /* Skip empty commands */
    if (buffer_index == 0) {
        fb_puts("> ");
        return;
    }
    
    /* Parse command and arguments */
    char **argv = strsplit(command_buffer," ");
    int argc = 0;
    while (argv[argc] != 0) {
        argc++;
    }
    
    /* Execute command */
    if (strncmp(argv[0], "help",4) == 0) {
        shell_help_command();
    } else if (strncmp(argv[0], "clear",5) == 0) {
        shell_clear_command();
    } else if (strncmp(argv[0], "echo",4) == 0) {
        shell_echo_command(argv);
    } else if (strncmp(argv[0], "about",5) == 0) {
        shell_about_command();
    } else if (strncmp(argv[0], "play",4) == 0) {
        shell_play_command();
    } else if (strncmp(argv[0], "set",3) == 0) {
        char **parts = strsplit(argv[1],"=");
        setvar(parts[0],parts[1]);
    } else if (strncmp(argv[0], "notepad",7) == 0) {
        notepad();
    } else if (strncmp(argv[0], "switch",6) == 0) {
        beep(1000);
    } else if (strncmp(argv[0], "start",5) == 0) {
        shell_execute_command_from_file();
    } else {
        fb_puts("Unknown command: ");
        fb_puts(argv[0]);
        fb_puts("\nType 'help' for available commands.\n");
    }
    
    /* Reset buffer and show prompt */
    buffer_index = 0;
    fb_puts("> ");
}

/** shell_init:
 *  Initializes the shell
 */
void shell_init(void)
{
    buffer_index = 0;
    fb_clear();
    unsigned char *d = (unsigned char *)0x00000000;
    unsigned int size = 0;
    while (*d == 0x00) {
        size++;
        d++;
    }
    char size_str[32];
    int_to_str(size,size_str);
    fb_puts(size_str);
    fb_puts("\n");
    extern char kernel_start;
    extern char kernel_end;

    unsigned int start = (unsigned int)&kernel_start;
    unsigned int end   = (unsigned int)&kernel_end;

    char buf[32];

    int_to_str(start, buf);
    fb_puts("start=");
    fb_puts(buf);
    fb_puts("\n");

    int_to_str(end, buf);
    fb_puts("end=");
    fb_puts(buf);
    fb_puts("\n");

    int_to_str(end - start, buf);
    fb_puts("size=");
    fb_puts(buf);
    fb_puts("\n");
    fb_puts("Welcome to Hydra OS!\n");
    fb_puts("Type 'help' for available commands.\n\n");
    fb_puts("> ");
}

/** shell_update:
 *  Updates the shell (call this in main loop)
 */
void shell_update(void)
{
    char c = keyboard_get_char();
    
    if (c != 0) {
        serial_write("GOT CHAR: ", 10);
        serial_write(&c, 1);
        serial_write("\n", 1);
        
        if (c == '\n') {
            /* Execute command */
            fb_putc('\n');
            shell_execute_command();
        } else if (c == '\b') {
            /* Handle backspace */
            if (buffer_index > 0) {
                buffer_index--;
                fb_putc('\b');
            }
        } else if (buffer_index < COMMAND_BUFFER_SIZE - 1) {
            /* Add character to buffer */
            command_buffer[buffer_index] = c;
            buffer_index++;
            fb_putc(c);
        }
    }
}