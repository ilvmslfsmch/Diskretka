#ifndef NUMERICAL_ONLY
#include <matplot/matplot.h>
#endif

#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using Vec = std::vector<double>;
using Function = std::function<double(double)>;

constexpr double eps = 1e-8;
constexpr double c = 0.64;
constexpr double a = 0.25, b = 4.75;

struct Result {
    Vec x;
    std::string status;
};

Result simpleIteration(const Function& phi, double x0) {
    Result r{{x0}, "iteration limit"};

    for (int k = 0; k < 60; ++k) {
        double x = r.x.back();
        double next = phi(x);

        if (!std::isfinite(next)) {
            r.status = "undefined";
            break;
        }

        r.x.push_back(next);

        if (std::abs(next - x) < eps && std::abs(next * next - c) < eps) {
            r.status = "converges";
            break;
        }

        if (r.x.size() >= 3 &&
            std::abs(next - r.x[r.x.size() - 3]) < eps) {
            r.status = "2-cycle";
            break;
        }

        if (std::abs(next) > 4.0) {
            r.status = "diverges (cutoff)";
            break;
        }
    }

    return r;
}

Result newton(const Function& f,
              const Function& df,
              const Function& domain,
              double x0) {
    Result r{{x0}, "iteration limit"};

    for (int k = 0; k < 50; ++k) {
        double x = r.x.back();

        if (domain(x) <= 0) {
            r.status = "outside domain";
            break;
        }

        double y = f(x);
        double d = df(x);

        if (!std::isfinite(y) || !std::isfinite(d) || std::abs(d) < 1e-14) {
            r.status = "undefined step";
            break;
        }

        double next = x - y / d;

        if (!std::isfinite(next)) {
            r.status = "undefined step";
            break;
        }

        r.x.push_back(next);

        if (domain(next) <= 0) {
            r.status = "outside domain";
            break;
        }

        if (std::abs(next - x) < eps && std::abs(f(next)) < eps) {
            r.status = "converges";
            break;
        }
    }

    return r;
}

void print(const std::string& name, const Result& r) {
    std::cout << "\n" << name << " : " << r.status << '\n';
    for (std::size_t k = 0; k < r.x.size(); ++k) {
        std::cout << "x[" << k << "] = " << r.x[k] << '\n';
    }
}

#ifndef NUMERICAL_ONLY
using namespace matplot;

template <typename T>
void set_line_width(const T& handle, double w) {
    if (handle) handle->line_width(w);
}

template <typename T>
void set_line_width(const std::vector<T>& handles, double w) {
    for (const auto& h : handles) {
        if (h) h->line_width(w);
    }
}

template <typename T>
void set_marker_size(const T& handle, double s) {
    if (handle) handle->marker_size(s);
}

template <typename T>
void set_marker_size(const std::vector<T>& handles, double s) {
    for (const auto& h : handles) {
        if (h) h->marker_size(s);
    }
}

void drawIteration(const Function& phi,
                   const Result& r,
                   double lo, double hi,
                   double root,
                   const std::string& name) {
    Vec x = linspace(lo, hi, 500);
    Vec y;
    y.reserve(x.size());
    for (double t : x) y.push_back(phi(t));

    set_line_width(plot(x, y, "b-"), 2.0);
    hold(on);

    plot(Vec{lo, hi}, Vec{lo, hi}, "k--");

    Vec sx{r.x[0]}, sy{r.x[0]};
    for (std::size_t k = 0; k + 1 < r.x.size(); ++k) {
        sx.push_back(r.x[k]);     sy.push_back(r.x[k + 1]);
        sx.push_back(r.x[k + 1]); sy.push_back(r.x[k + 1]);
    }

    set_line_width(plot(sx, sy, "r-"), 1.6);
    set_marker_size(plot(Vec{root}, Vec{root}, "ko"), 6.0);
    set_marker_size(plot(Vec{r.x[0]}, Vec{r.x[0]}, "ro"), 6.0);

    xlim({lo, hi});
    ylim({lo, hi});
    title(name);
    xlabel("x");
    ylabel("phi(x), x");
    grid(on);
    hold(off);
}

void drawNewton(const Function& f,
                const Function& domain,
                const Result& r,
                bool reflected,
                double root,
                const std::string& name) {
    const double lo = -3.0, hi = 8.0;

    Vec x = linspace(reflected ? lo : 0.12,
                     reflected ? 4.88 : hi,
                     600);
    Vec y;
    y.reserve(x.size());
    for (double t : x) y.push_back(f(t));

    set_line_width(plot(x, y, "b-"), 2.0);
    hold(on);

    plot(Vec{lo, hi}, Vec{0.0, 0.0}, "k-");
    plot(Vec{a, a}, Vec{-3.0, 3.0}, "k--");
    plot(Vec{b, b}, Vec{-3.0, 3.0}, "k--");

    double edge = reflected ? 5.0 : 0.0;
    plot(Vec{edge, edge}, Vec{-3.0, 3.0}, "m:");

    Vec sx, sy;
    if (!r.x.empty() && domain(r.x[0]) > 0) {
        sx.push_back(r.x[0]);
        sy.push_back(0.0);

        for (std::size_t k = 0; k + 1 < r.x.size(); ++k) {
            if (domain(r.x[k]) <= 0) break;
            sx.push_back(r.x[k]);
            sy.push_back(f(r.x[k]));
            sx.push_back(r.x[k + 1]);
            sy.push_back(0.0);
        }

        set_line_width(plot(sx, sy, "r-"), 1.6);
    }

    set_marker_size(plot(Vec{r.x.front()}, Vec{0.0}, "ro"), 6.0);
    set_marker_size(plot(Vec{root}, Vec{0.0}, "ko"), 6.0);

    if (r.status == "outside domain") {
        set_marker_size(plot(Vec{r.x.back()}, Vec{0.0}, "rx"), 9.0);
    }

    xlim({lo, hi});
    ylim({-3.0, 3.0});
    title(name);
    xlabel("x");
    ylabel("f(x)");
    grid(on);
    hold(off);
}
#endif

void runTask1() {
    std::cout << "\nЗАДАНИЕ 1: простые итерации\n";

    Function phi1 = [](double x) { return x + x * x - c; };
    Function phi2 = [](double x) { return c / x; };
    Function phi3 = [](double x) { return 0.5 * (x + c / x); };

    Result r1    = simpleIteration(phi1,  0.9);
    Result r1neg = simpleIteration(phi1, -0.65);
    Result r2    = simpleIteration(phi2,  0.9);
    Result r3    = simpleIteration(phi3,  0.9);

    print("1a: positive root", r1);
    print("1a: negative root", r1neg);
    print("1b", r2);
    print("1c", r3);

#ifndef NUMERICAL_ONLY
    auto fig1 = figure(true);
    fig1->size(1200, 900);

    subplot(2, 2, 1);
    drawIteration(phi1, r1, 0.0, 4.0, 0.8, "1a: diverges");

    subplot(2, 2, 2);
    drawIteration(phi1, r1neg, -1.05, -0.5, -0.8,
                  "1a: negative root, converges");

    subplot(2, 2, 3);
    drawIteration(phi2, r2, 0.65, 1.05, 0.8, "1b: two-cycle");

    subplot(2, 2, 4);
    drawIteration(phi3, r3, 0.65, 1.05, 0.8, "1c: converges");

    save("iteration.png");
    std::cout << "\nСохранён файл: iteration.png\n";
#endif
}

struct Case {
    std::string name;
    Function f, df, domain;
    bool reflected;
    double root;
};

Case getNewtonCase(int id) {
    switch (id) {
        case 1:
            return {
                "2a: -log(5-x)",
                [](double x) { return -std::log(5.0 - x); },
                [](double x) { return 1.0 / (5.0 - x); },
                [](double x) { return 5.0 - x; },
                true,
                4.0
            };
        case 2:
            return {
                "2b: log(5-x)",
                [](double x) { return std::log(5.0 - x); },
                [](double x) { return -1.0 / (5.0 - x); },
                [](double x) { return 5.0 - x; },
                true,
                4.0
            };
        case 3:
            return {
                "2c: log(x)",
                [](double x) { return std::log(x); },
                [](double x) { return 1.0 / x; },
                [](double x) { return x; },
                false,
                1.0
            };
        case 4:
            return {
                "2d: -log(x)",
                [](double x) { return -std::log(x); },
                [](double x) { return -1.0 / x; },
                [](double x) { return x; },
                false,
                1.0
            };
        default:
            return {
                "unknown",
                [](double) { return 0.0; },
                [](double) { return 0.0; },
                [](double) { return 1.0; },
                false,
                0.0
            };
    }
}

void runNewtonCaseSingle(int id) {
    Case p = getNewtonCase(id);

    std::cout << "\n ЗАДАНИЕ 2: " << p.name ;

    Result ra = newton(p.f, p.df, p.domain, a);
    Result rb = newton(p.f, p.df, p.domain, b);

    print(p.name + ", x0=a", ra);
    print(p.name + ", x0=b", rb);

#ifndef NUMERICAL_ONLY
    auto fig = figure(true);
    fig->size(1300, 600);

    subplot(1, 2, 1);
    drawNewton(p.f, p.domain, ra, p.reflected, p.root,
               p.name + ", x0=a: " + ra.status);

    subplot(1, 2, 2);
    drawNewton(p.f, p.domain, rb, p.reflected, p.root,
               p.name + ", x0=b: " + rb.status);

    std::string fn = "newton_case_" + std::to_string(id) + ".png";
    save(fn);
    std::cout << "\nСохранён файл: " << fn << "\n";
#endif
}

void runNewtonAllCases() {
    std::cout << "\nЗАДАНИЕ 2: все случаи\n";

#ifndef NUMERICAL_ONLY
    auto fig = figure(true);
    fig->size(1300, 1700);
#endif

    for (int id = 1; id <= 4; ++id) {
        Case p = getNewtonCase(id);

        Result ra = newton(p.f, p.df, p.domain, a);
        Result rb = newton(p.f, p.df, p.domain, b);

        print(p.name + ", x0=a", ra);
        print(p.name + ", x0=b", rb);

#ifndef NUMERICAL_ONLY
        subplot(4, 2, 2 * (id - 1) + 1);
        drawNewton(p.f, p.domain, ra, p.reflected, p.root,
                   p.name + ", x0=a: " + ra.status);

        subplot(4, 2, 2 * (id - 1) + 2);
        drawNewton(p.f, p.domain, rb, p.reflected, p.root,
                   p.name + ", x0=b: " + rb.status);
#endif
    }

#ifndef NUMERICAL_ONLY
    save("newton.png");
    std::cout << "\nСохранён файл: newton.png\n";
#endif
}

int main() {
    std::cout << std::fixed << std::setprecision(10);

    int choice = 0;

    do {
        std::cout << "\n МЕНЮ\n";
        std::cout << "1 - Задание 1 (простые итерации)\n";
        std::cout << "2 - Задание 2, случай a (-log(5-x))\n";
        std::cout << "3 - Задание 2, случай b (log(5-x))\n";
        std::cout << "4 - Задание 2, случай c (log(x))\n";
        std::cout << "5 - Задание 2, случай d (-log(x))\n";
        std::cout << "6 - Задание 2: все случаи (newton.png)\n";
        std::cout << "0 - Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                runTask1();
                break;
            case 2:
                runNewtonCaseSingle(1);
                break;
            case 3:
                runNewtonCaseSingle(2);
                break;
            case 4:
                runNewtonCaseSingle(3);
                break;
            case 5:
                runNewtonCaseSingle(4);
                break;
            case 6:
                runNewtonAllCases();
                break;
            case 0:
                std::cout << "Выход.\n";
                break;
            default:
                std::cout << "Неверный выбор, повторите.\n";
        }
    } while (choice != 0);

    return 0;
}
