#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <assert.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>

const double m_k_conv_factor = 1.609344;

int select_conversion(void) {
    long int selection = 0;
    char input[4];
    printf("What do you want to convert?\n");
    printf("1: Celsius to Fahrenheit\n");
    printf("2: Fahrenheit to Celsius\n");
    printf("3: Kilometers to miles\n");
    printf("4: Miles to kilometers\n");
    
    while (!(selection == 1 || selection == 2 || selection == 3 || selection == 4) && fgets(input, sizeof(input), stdin) != NULL) {
        char *end;
        errno = 0;
        selection = strtol(input, &end, 10);
        if (!(*end == '\n' || *end == '\0') || end == input) {
            printf("not a whole number\n");
        } else if (errno == ERANGE) {
            printf("out of range\n");
        }
    }
    
    return selection;
}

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
    char text[10];
    enum result r = SUCCESS;
    while (r != END_OF_INPUT) {
        r = read_line(text, sizeof(text));
        switch (r) {
            case SUCCESS:
                printf("Success\n");
                break;
            case TOO_LONG:
                printf("Too long\n");
                break;
            case END_OF_INPUT:
                printf("End of input\n");
                break;
        }
    }
    return 0;
}