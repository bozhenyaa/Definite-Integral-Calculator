#include <iostream>
#include <cmath>
#include <fstream>
#include <vector>
#include <iomanip>
#include <memory>
#include <string>
#include <algorithm>
#include "exprtk.hpp"
#include <sstream>
#include <windows.h>
#include <conio.h>

using namespace std;

class Function {
public:
    virtual double evaluate(double x) const = 0;
    virtual string name() const = 0;
    virtual string get_expression() const = 0;
    virtual ~Function() = default;
};

typedef exprtk::symbol_table<double> symbol_table_t;
typedef exprtk::expression<double> expression_t;
typedef exprtk::parser<double> parser_t;

class UserFunction : public Function {
private:
    string expression_string;
    expression_t expression;
    symbol_table_t symbol_table;
    parser_t parser;
    double x;

public:
    UserFunction(const string& expr) : expression_string(expr), x(0.0) {
        symbol_table.add_variable("x", x);
        symbol_table.add_constants();
        expression.register_symbol_table(symbol_table);
        if (!parser.compile(expression_string, expression)) {
            throw runtime_error("Failed to compile expression");
        }
    }

    double evaluate(double x_val) const override {
        const_cast<UserFunction*>(this)->x = x_val;
        return expression.value();
    }

    string name() const override {
        return "f(x) = " + expression_string;
    }

    string get_expression() const override {
        return expression_string;
    }
};

class IntegrationMethod {
public:
    virtual double integrate(const Function& f, double a, double b, double eps) const = 0;
    virtual string name() const = 0;
    virtual ~IntegrationMethod() = default;
};

class RectangleMethod : public IntegrationMethod {
public:
    double integrate(const Function& f, double a, double b, double eps) const override {
        int n = 10;
        double step = (b - a) / n;
        double s1 = 0.0;
        for (int i = 0; i < n; ++i) {
            s1 += f.evaluate(a + i * step) * step;
        }
        double s2, ds;
        do {
            n *= 2;
            step = (b - a) / n;
            s2 = 0.0;
            for (int i = 0; i < n; ++i) {
                s2 += f.evaluate(a + i * step) * step;
            }
            ds = fabs(s2 - s1);
            s1 = s2;
        } while (ds > eps);
        return s1;
    }

    string name() const override {
        return "Rectangle Method";
    }
};

class TrapezoidMethod : public IntegrationMethod {
public:
    double integrate(const Function& f, double a, double b, double eps) const override {
        int n = 10;
        double h = (b - a) / n;
        double s1 = (f.evaluate(a) + f.evaluate(b)) / 2.0;
        for (int i = 1; i < n; ++i) {
            s1 += f.evaluate(a + i * h);
        }
        s1 *= h;
        double s2, ds;
        do {
            n *= 2;
            h = (b - a) / n;
            s2 = (f.evaluate(a) + f.evaluate(b)) / 2.0;
            for (int i = 1; i < n; ++i) {
                s2 += f.evaluate(a + i * h);
            }
            s2 *= h;
            ds = fabs(s2 - s1);
            s1 = s2;
        } while (ds > eps);
        return s1;
    }

    string name() const override {
        return "Trapezoidal Method";
    }
};

class SimpsonMethod : public IntegrationMethod {
public:
    double integrate(const Function& f, double a, double b, double eps) const override {
        int n = 10;
        if (n % 2 != 0) n++;
        double h = (b - a) / n;
        double s1 = f.evaluate(a) + f.evaluate(b);
        for (int i = 1; i < n; i += 2) {
            s1 += 4 * f.evaluate(a + i * h);
        }
        for (int i = 2; i < n; i += 2) {
            s1 += 2 * f.evaluate(a + i * h);
        }
        s1 *= h / 3;
        double s2, ds;
        do {
            n *= 2;
            if (n % 2 != 0) n++; // n парне
            h = (b - a) / n;
            s2 = f.evaluate(a) + f.evaluate(b);
            for (int i = 1; i < n; i += 2) {
                s2 += 4 * f.evaluate(a + i * h);
            }
            for (int i = 2; i < n; i += 2) {
                s2 += 2 * f.evaluate(a + i * h);
            }
            s2 *= h / 3;
            ds = fabs(s2 - s1);
            s1 = s2;
        } while (ds > eps);
        return s1;
    }

    string name() const override {
        return "Simpson's rule";
    }
};

struct IntegralData {
    string function_expr;
    double a, b;
    double eps;
    double result;
    string method_name;
};

class Result {
private:
    string function_str;
    string method_name;
    double a, b, eps, value;

public:

    Result(const string& func_str, const string& method, double a, double b, double eps, double val)
        : function_str(func_str), method_name(method), a(a), b(b), eps(eps), value(val) {}

    void print() const {
        cout << fixed << setprecision(6);
        cout << "Function: " << function_str << "\n";
        cout << "Method: " << method_name << "\n";
        cout << "Interval: [" << a << ", " << b << "]\n";
        cout << "Precision: " << eps << "\n";
        cout << "Result of integration: " << value << endl;
    }
};

static void save_integral_data_to_file(const IntegralData& data) {
    string filename;
    cout << "Enter file's name for saving: ";
    cin >> filename;
    
    ofstream outFile(filename + ".txt", ios::app);

    if (outFile.is_open()) {
        outFile << "Function: " << data.function_expr << "\n";
        outFile << "Interval: [" << data.a << ", " << data.b << "]\n";
        outFile << "Precision: " << data.eps << "\n";
        outFile << "Method: " << data.method_name << "\n";
        outFile << "Result: " << data.result << "\n";
        outFile << "-----------------------------\n";
        outFile.close();
        cout << "Data saved to the file:  '" << filename << ".txt'.\n";
    } else {
        cerr << "Error whille opening the file!\n";
    }
}

HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

static void GoToXY(short x, short y) {
    SetConsoleCursorPosition(hStdOut, { static_cast<SHORT>(x), static_cast<SHORT>(y) });
}

static void ConsoleCursorVisible(bool show, short size = 1) {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hStdOut, &cursorInfo);
    cursorInfo.bVisible = show;
    cursorInfo.dwSize = size;
    SetConsoleCursorInfo(hStdOut, &cursorInfo);
}

static void drawMenu(const vector<string>& menuItems, int active_menu, short x, short y) {
    system("CLS");
    for (size_t i = 0; i < menuItems.size(); ++i) {
        GoToXY(x, y + static_cast<short>(i));
        if (static_cast<int>(i) == active_menu) {
        
            SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
        } else {
       
            SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        }
        cout << menuItems[i];
    }
}

static int chooseIntegrationMethod(const vector<shared_ptr<IntegrationMethod>>& methods) {
    const short x = 10, y = 5;
    int active = 0;
    while (true) {
        system("CLS");
        cout << "Choose integration method:\n\n";
        for (size_t i = 0; i < methods.size(); ++i) {
            if (static_cast<int>(i) == active) {
                SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
            } else {
                SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
            }
            cout << (i + 1) << ". " << methods[i]->name() << "\n";
        }
        SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);

        char ch = _getch();
        if (ch == -32) ch = _getch();

        if (ch == 72) { // up
            active = (active - 1 + static_cast<int>(methods.size())) % methods.size();
        } else if (ch == 80) { // down
            active = (active + 1) % methods.size();
        } else if (ch == 13) { // enter
            return active;
        }
    }
}

double readValidatedInput(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Invalid input! Please enter a valid number.\n";
        }
    }
}

int main() {
    setlocale(LC_ALL, "");
    ConsoleCursorVisible(false);

    vector<string> mainMenu = {
        "Enter a function",
        "Extract function from a file",
        "Help center",
        "Exit"
    };

    vector<shared_ptr<IntegrationMethod>> methods = {
        make_shared<RectangleMethod>(),
        make_shared<TrapezoidMethod>(),
        make_shared<SimpsonMethod>()
    };

    string expr; // функція

    while (true) {
        drawMenu(mainMenu, 0, 10, 5);
        int active_menu = 0;
        char ch = 0;

        while (true) {
            drawMenu(mainMenu, active_menu, 10, 5);
            ch = _getch();
            if (ch == -32 ||ch==224) ch = _getch();

            if (ch == 72) { // up
                active_menu = (active_menu - 1 + (int)mainMenu.size()) % (int)mainMenu.size();
            } else if (ch == 80) { // down
                active_menu = (active_menu + 1) % (int)mainMenu.size();
            } else if (ch == 13) { // enter
                break;
            } else if (ch == 27) { // ESC
                return 0;
            }
        }

        system("CLS");
        SetConsoleTextAttribute(hStdOut, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

        if (active_menu == 0) {
       
            cout << "Enter the function as a string (e.g., sin(x), x^2 + 3*x): \n";
            
            getline(cin, expr);
            try {
                UserFunction f(expr);

                double a = readValidatedInput("Enter the lower bound (a): ");
                double b = readValidatedInput("Enter the upper bound (b): ");
                if (a >= b) {
                    cerr << "Invalid interval: 'a' must be less than 'b'.\n";
                    system("pause");
                    continue;
                }
              
                try {
                    for (double test = a; test <= b; test += (b - a) / 10) {
                        double y = f.evaluate(test);
                        if (isnan(y) || isinf(y)) {
                            throw runtime_error("Function has invalid values in the interval.");
                        }
                    }
                }
                catch (const exception& e) {
                    cerr << "Function error in interval: " << e.what() << "\n";
                    system("pause");
                    continue;
                }

                double eps;
                while (true) {
                    eps = readValidatedInput("Enter the desired precision (epsilon): ");
                    if (eps > 0) break;
                    cerr << "Precision must be a positive number.\n";
                }

                int methodIndex = chooseIntegrationMethod(methods);
                double resultValue = methods[methodIndex]->integrate(f, a, b, eps);
                Result res(expr, methods[methodIndex]->name(), a, b, eps, resultValue);
                res.print();

                IntegralData data{ expr, a, b, eps, resultValue, methods[methodIndex]->name() };

                cout << "\nWould you like to save the data into a file? (y/n): ";
                char saveCh;
                cin >> saveCh;
                if (saveCh == 'y' || saveCh == 'Y') {
                    save_integral_data_to_file(data);
                }

            } catch (const exception& e) {
                cerr << "Error: " << e.what() << "\n";
            }
        }
                else if (active_menu == 1) {
           
            cout << "Enter the file's full name: ";
            string filename;
            cin >> filename;

            ifstream inFile(filename);
            if (!inFile.is_open()) {
                cerr << "Could not open the file!\n";
                system("pause");
                continue;
            }

            vector<IntegralData> integralsFromFile;
            string line;
            while (getline(inFile, line)) {
                if (line.empty()) continue;
                try {
                   
                    istringstream iss(line);
                    string fexpr;
                    double a, b, eps;
                    iss >> ws;
                    getline(iss, fexpr, ';'); 
                    iss >> a >> b >> eps;
                    if (fexpr.empty()) continue;
                    integralsFromFile.push_back({ fexpr, a, b, eps });
                }
                catch (...) {
                    cerr << "Formatting error.\n";
                }
            }
            inFile.close();

            if (integralsFromFile.empty()) {
                cout << "File is empty\n";
                system("pause");
                continue;
            }

            cout << "There are " << integralsFromFile.size() << " integrals in the file.\n";

            for (const auto& integral : integralsFromFile) {
                try {
                    UserFunction f(integral.function_expr);
                    cout << "\nFunction: " << integral.function_expr << endl;
                    cout << "Interval: [" << integral.a << ", " << integral.b << "]\n";
                    cout << "Precision(epsilon): " << integral.eps << "\n";

                    int methodIndex = chooseIntegrationMethod(methods);
                    cout << "Selected method: " << methods[methodIndex]->name() << endl;
                    double resultValue = methods[methodIndex]->integrate(f, integral.a, integral.b, integral.eps);
                    Result res(integral.function_expr, methods[methodIndex]->name(), integral.a, integral.b, integral.eps, resultValue);
                    res.print();

                    IntegralData data{
                        integral.function_expr,
                        integral.a,
                        integral.b,
                        integral.eps,
                        resultValue,
                        methods[methodIndex]->name()
                    };

                    cout << "\nWould you like to save the data into a file? (y/n): ";
                    char saveCh;
                    cin >> saveCh;
                    if (saveCh == 'y' || saveCh == 'Y') {
                        save_integral_data_to_file(data);
                    }


                }
                catch (const exception& e) {
                    cerr << "Error while compiling the function: " << e.what() << "\n";
                }
            }
            cout << "\nPress any key to get back to the menu...";
            _getch();
        }
        else if (active_menu == 2) {
       
            cout << "This application calculates definite integrals using various numerical integration methods.\n";
            cout << "The programme is made by IASA student Bozhena Pushkar.\n";
            cout << "You can enter the function manually or load it from a file.\n";
            cout << "When entering a function, make sure the format is following:f(x); a b eps.\n ";
            cout << "Available methods:\n";

            for (const auto& m : methods) {
                cout << " - " << m->name() << endl;
            }
            cout << "\nPress any key to get back to the menu...";
            _getch();
        }
        else if (active_menu == 3) {
      
            SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_INTENSITY);
            cout << "See you next time!\n";
            break;
        }

        SetConsoleTextAttribute(hStdOut, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    }

    ConsoleCursorVisible(true);
    return 0;
}