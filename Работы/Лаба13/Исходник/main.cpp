#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

double exact_func(double x) {
    return 0.5 * std::log((1.0 + x) / (1.0 - x));
}

double cheb_sum_func(double x, const std::vector<double>& c, int n) {
    if (n <= 0) return 0.0;
    
    double t = x; 
    
    double s = c[0] / 2.0; 
    
    if (n > 1) {
        double T0 = 1.0;
        double T1 = t;
        s += c[1] * T1;
        
        for (int k = 2; k < n; k++) {
            double T2 = 2.0 * t * T1 - T0;
            s += c[k] * T2;
            T0 = T1;
            T1 = T2;
        }
    }
    return s;
}

int main() {
    double x = 0.99; 
    double exact = exact_func(x);
    double eps = 1e-2;
    
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Точное значение f(" << x << ") = " << exact << "\n";
    std::cout << "Требуемая точность: " << eps << "\n\n";

    double taylor_sum = 0.0;
    int taylor_terms = 0;
    
    for (int k = 0; ; k++) {
        double term = std::pow(x, 2 * k + 1) / (2 * k + 1);
        taylor_sum += term;
        taylor_terms++;
        
        if (std::abs(taylor_sum - exact) < eps) {
            break;
        }
    }
    
    std::cout << "1. Ряд Тейлора:\n";
    std::cout << "   Слагаемых: " << taylor_terms << "\n";
    std::cout << "   Значение:  " << taylor_sum << "\n";
    std::cout << "   Погрешность:    " << std::abs(taylor_sum - exact) << "\n\n";

    int N = 300; 
    std::vector<double> c(N, 0.0);
    
    for (int k = 0; k < N; k++) {
        double sum = 0.0;
        for (int j = 0; j < N; j++) {
            double x_j = std::cos(M_PI * (j + 0.5) / N);
            sum += exact_func(x_j) * std::cos(k * M_PI * (j + 0.5) / N);
        }
        if (k == 0) c[k] = sum / N;
        else        c[k] = 2.0 * sum / N;
    }

    double cheb_sum = 0.0;
    int cheb_terms = 0;
    
    for (int n = 1; n <= N; n++) {
        cheb_sum = cheb_sum_func(x, c, n); 
        
        if (std::abs(cheb_sum - exact) < eps) {
            cheb_terms = n;
            break;
        }
    }
    
    std::cout << "2. Ряд Чебышева:\n";
    std::cout << "   Слагаемых: " << cheb_terms << "\n";
    std::cout << "   Значение:  " << cheb_sum << "\n";
    std::cout << "   Погрешность:    " << std::abs(cheb_sum - exact) << "\n\n";

    return 0;
}
