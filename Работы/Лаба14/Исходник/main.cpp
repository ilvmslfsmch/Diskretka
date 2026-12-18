#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <limits>
#include "matplot/matplot.h"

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

double f(double x) {
    return std::abs(std::sin(x));
}

double df_analytic(double x) {
    double s = std::sin(x);
    if (std::abs(s) < 1e-9) return std::numeric_limits<double>::quiet_NaN();
    return std::cos(x) * (s > 0 ? 1.0 : -1.0);
}

double df_forward(double x, double h) {
    return (f(x + h) - f(x)) / h;
}

double df_central(double x, double h) {
    return (f(x + h) - f(x - h)) / (2.0 * h);
}

double df_high_order(double x, double h) {
    return (-f(x + 2*h) + 8*f(x + h) - 8*f(x - h) + f(x - 2*h)) / (12.0 * h);
}

int main() {
    std::vector<double> x_vals = matplot::linspace(-M_PI, 2 * M_PI, 1000);
    double h = 0.1;

    std::vector<double> y_orig(x_vals.size());
    std::vector<double> y_anal(x_vals.size());
    std::vector<double> y_fwd(x_vals.size());
    std::vector<double> y_cen(x_vals.size());
    std::vector<double> y_high(x_vals.size());

    for (size_t i = 0; i < x_vals.size(); i++) {
        double x = x_vals[i];
        y_orig[i] = f(x);
        y_anal[i] = df_analytic(x);
        y_fwd[i]  = df_forward(x, h);
        y_cen[i]  = df_central(x, h);
        y_high[i] = df_high_order(x, h);
    }

    matplot::cla();
    matplot::hold(matplot::on);

    set_line_width(matplot::plot(x_vals, y_orig, "k-"), 2.0);
    set_line_width(matplot::plot(x_vals, y_anal, "g--"), 2.0);

    matplot::xlim({1e-12, 1e0});
    matplot::ylim({1e-17, 1e0});
    matplot::title("Исходная функция y = |sin(x)| и её производная");
    matplot::xlabel("x");
    matplot::ylabel("y");
    matplot::grid(matplot::on);
    matplot::legend({"y = |sin(x)|", "Аналитическая y'(x)"});

    matplot::save("plot1_function.png");
    std::cout << "Сохранен файл: plot1_function.png" << std::endl;
    matplot::hold(matplot::off);

    matplot::cla();
    matplot::hold(matplot::on);

    set_line_width(matplot::plot(x_vals, y_anal, "g-"), 2.0);
    matplot::plot(x_vals, y_fwd, "r--");
    matplot::plot(x_vals, y_cen, "b--");
    matplot::plot(x_vals, y_high, "m:");

    matplot::xlim({-M_PI, 2 * M_PI});
    matplot::ylim({-1.5, 1.5});
    matplot::title("Сравнение численных методов (h = 0.1)");
    matplot::xlabel("x");
    matplot::ylabel("y'");
    matplot::grid(matplot::on);
    matplot::legend({"Аналитическая", "Несимметричная", "Симметричная", "Высший порядок"});

    matplot::save("plot2_numerical.png");
    std::cout << "Сохранен файл: plot2_numerical.png" << std::endl;
    matplot::hold(matplot::off);

    std::cout << "\nПоиск оптимального шага h (в точке x = pi/4):\n";
    std::cout << std::setw(10) << "h"
              << std::setw(20) << "Err(Forward)"
              << std::setw(20) << "Err(Central)"
              << std::setw(20) << "Err(High Order)" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    double x_test = M_PI / 4.0;
    double exact = df_analytic(x_test);

    double min_err_f = std::numeric_limits<double>::max();
    double min_err_c = std::numeric_limits<double>::max();
    double min_err_h = std::numeric_limits<double>::max();

    double best_h_f = 0.0;
    double best_h_c = 0.0;
    double best_h_h = 0.0;

    std::vector<double> h_list;
    std::vector<double> err_f_list, err_c_list, err_h_list;

    for (int power = 1; power <= 12; power++) {
        double h_test = std::pow(10.0, -power);

        double err_f = std::abs(df_forward(x_test, h_test) - exact);
        double err_c = std::abs(df_central(x_test, h_test) - exact);
        double err_h = std::abs(df_high_order(x_test, h_test) - exact);

        h_list.push_back(h_test);
        err_f_list.push_back(err_f);
        err_c_list.push_back(err_c);
        err_h_list.push_back(err_h);

        std::cout << std::setw(10) << h_test
                  << std::setw(20) << err_f
                  << std::setw(20) << err_c
                  << std::setw(20) << err_h << std::endl;

        if (err_f < min_err_f) {
            min_err_f = err_f;
            best_h_f = h_test;
        }
        if (err_c < min_err_c) {
            min_err_c = err_c;
            best_h_c = h_test;
        }
        if (err_h < min_err_h) {
            min_err_h = err_h;
            best_h_h = h_test;
        }
    }

    std::cout << std::string(70, '-') << std::endl;
    std::cout << std::scientific << std::setprecision(2);

    std::cout << "Оптимальный шаг для Несимметричной схемы: h = " << best_h_f
              << " (min error = " << min_err_f << ")" << std::endl;

    std::cout << "Оптимальный шаг для Симметричной схемы:    h = " << best_h_c
              << " (min error = " << min_err_c << ")" << std::endl;

    std::cout << "Оптимальный шаг для Схемы высшего порядка: h = " << best_h_h
              << " (min error = " << min_err_h << ")" << std::endl;

    std::vector<double> h_plot(h_list.rbegin(), h_list.rend());
    std::vector<double> ef_plot(err_f_list.rbegin(), err_f_list.rend());
    std::vector<double> ec_plot(err_c_list.rbegin(), err_c_list.rend());
    std::vector<double> eh_plot(err_h_list.rbegin(), err_h_list.rend());

    const double tiny = 1e-18;
    for (double& v : ef_plot) if (v <= 0) v = tiny;
    for (double& v : ec_plot) if (v <= 0) v = tiny;
    for (double& v : eh_plot) if (v <= 0) v = tiny;

    matplot::cla();
    matplot::hold(matplot::on);

    auto lf = matplot::loglog(h_plot, ef_plot, "r-o");
    set_line_width(lf, 1.5);

    auto lc = matplot::loglog(h_plot, ec_plot, "b-s");
    set_line_width(lc, 1.5);

    auto lh = matplot::loglog(h_plot, eh_plot, "m-^");
    set_line_width(lh, 1.5);

    matplot::title("Зависимость ошибки от шага h (x = pi/4)");
    matplot::xlabel("h (шаг)");
    matplot::ylabel("Абсолютная ошибка");
    matplot::grid(matplot::on);
    matplot::legend({
        "Несимметричная O(h)",
        "Симметричная O(h^2)",
        "Высший порядок O(h^4)"
    });

    matplot::save("plot3_error_vs_h_old.png");
    std::cout << "Сохранен файл: plot3_error_vs_h.png" << std::endl;
    matplot::hold(matplot::off);

    return 0;
}
