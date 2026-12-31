#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

const double m_k_conv_factor = 1.609344;

double c_to_f(double c) {
    return c * 9.0 / 5.0 + 32.0;
}

double f_to_c(double f) {
    return (f - 32.0) * 5.0 / 9.0;
}

double k_to_m(double k) {
    return k / m_k_conv_factor;
}

double m_to_k(double m) {
    return m * m_k_conv_factor;
}

bool is_close_enough(double actual, double expected) {
    double tol = 0.000001;
    if (fabs(actual - expected) < tol) {
        return true;
    }
    return false;
}

bool parse_double(const char *text, double *d) {
    char *end;
    errno = 0;
    double val = strtod(text, &end);
    if (!(*end == '\n' || *end == '\0') || end == text) {
        return false;
    }
    if (errno == ERANGE) {
        return false;
    }
    if (!isfinite(val)) {
        return false;
    }
    *d = val;
    return true;
}

enum result {SUCCESS, TOO_LONG, END_OF_INPUT};

enum result read_line(char *line, size_t size) {
    if (fgets(line, (int)size, stdin) == NULL) {
        return END_OF_INPUT;
    }
    if (strchr(line, '\n') == NULL) {
        int ch = getchar();
        while (ch != EOF && ch != '\n') {
            ch = getchar();
        }
        return TOO_LONG;
    }
    return SUCCESS;
}

bool get_value(double *num) {
    char value[100];
    while (true) {
        printf("Enter the value to be converted: ");
        enum result r = read_line(value, sizeof(value));
        switch (r) {
        case SUCCESS:
            if (parse_double(value, num)) {
                return true;
            }
            printf("Invalid entry.\n");
            break;

        case TOO_LONG:
            printf("Input is too long.\n");
            break;

        case END_OF_INPUT:
            printf("No input entered. Exiting program.\n");
            return false;
        }
    }
}

void run_tests(void) {
    assert(is_close_enough(c_to_f(0.0), 32.0));
    assert(is_close_enough(f_to_c(98.6), 37.0));
    assert(is_close_enough(c_to_f(-40.0), -40.0));
    assert(is_close_enough(f_to_c(212), 100.0));
    assert(is_close_enough(m_to_k(1), 1.609344));
    assert(is_close_enough(k_to_m(10), 6.213712));

    double val;
    assert(parse_double("5", &val));
    assert(val == 5.0);
    assert(parse_double("-5\n", &val));
    assert(val == -5.0);
    assert(parse_double("-5e-8\n", &val));
    assert(val == -.00000005);
    assert(parse_double("-5e5\n", &val));
    assert(val == -500000.0);
    assert(!parse_double("5e-4.5\n", &val));
    assert(!parse_double("\n", &val));
    assert(!parse_double("1e999\n", &val));
    assert(!parse_double("5abc\n", &val));
    assert(!parse_double("abc\n", &val));
    assert(!parse_double("inf\n", &val));
    assert(!parse_double("nan\n", &val));
    assert(!parse_double("42 \n", &val));
    assert(val == -500000.0);
}

int main(void) {
    run_tests();

    char input[100];
    while (true) {
        printf("What do you want to convert?\n");
        printf("1: Celsius to Fahrenheit\n");
        printf("2: Fahrenheit to Celsius\n");
        printf("3: Kilometers to miles\n");
        printf("4: Miles to kilometers\n");
        printf("5: Quit\n");
        enum result r = read_line(input, sizeof(input));
        bool exit_loop = false;
        if (r == SUCCESS) {
            if (input[1] == '\n') {
                bool is_valid_num = false;
                double user_entry;
                switch (input[0]) {
                    case '1':
                        printf("You chose 1: Celsius to Fahrenheit\n");
                        is_valid_num = get_value(&user_entry);
                        break;
                    case '2':
                        printf("You chose 2: Fahrenheit to Celsius\n");
                        is_valid_num = get_value(&user_entry);
                        break;
                    case '3':
                        printf("You chose 3: Kilometers to miles\n");
                        is_valid_num = get_value(&user_entry);
                        break;
                    case '4':
                        printf("You chose 4: Miles to kilometers\n");
                        is_valid_num = get_value(&user_entry);
                        break;
                    case '5':
                        printf("You chose 5: Quit\nGoodbye.\n");
                        exit_loop = true;
                        break;
                    default:
                        printf("Not a menu option.\n");
                        break;
                }
                if (!is_valid_num) {
                    exit_loop = true;
                } else {
                    printf("User entered %.2lf.\n", user_entry);
                    switch (input[0]) {
                        case '1':
                            printf("%.2lf°C is %.2lf°F.\n", user_entry, c_to_f(user_entry));
                            break;
                        case '2':
                            printf("%.2lf°F is %.2lf°C.\n", user_entry, f_to_c(user_entry));
                            break;
                        case '3':
                            printf("%.2lf km is %.2lf mi.\n", user_entry, k_to_m(user_entry));
                            break;
                        case '4':
                            printf("%.2lf mi is %.2lf km.\n", user_entry, m_to_k(user_entry));
                            break;
                    }
                }
            } else {
                printf("Not a menu option.\n");
            }
        }
        if (r == TOO_LONG) {
            printf("Input entered was too long.\n");
        }
        if (r == END_OF_INPUT) {
            printf("No input entered. Exiting program.\n");
            exit_loop = true;
        }
        if (exit_loop) {
            break;
        }
    }
    return 0;
}