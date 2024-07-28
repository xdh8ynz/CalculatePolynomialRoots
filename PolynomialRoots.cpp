/********************************************************
        ПРИБЛИЖЕННОЕ ВЫЧИСЛЕНИЕ КОРНЕЙ МНОГОЧЛЕНА
                 с помощью ряда Штурма
          и локализации корней методом бисекции
********************************************************/

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <cmath>
#include <iomanip>
using namespace std;


//Функция, возвращающая степень многочлена, введённого в строку
int find_degree(string polynomial)
{
    int degree = 1;
    string cur_degree;
    //Определим степень многочлена
    for (int i = 0; i < (int)polynomial.length(); ++i)
    {
        //Встретили знак степени ==> следующие символы сама степень
        //(до знака разделителя)
        if (polynomial[i] == '^')
        {
            for (int j = i + 1; j < (int)polynomial.length(); j++)
            {
                //встретили знак разделителя ==> степень закончилась
                if (polynomial[j] == '+' || polynomial[j] == '-')
                    break;
                cur_degree.push_back(polynomial[j]);
            }
            break;
        }
    }
    if (!cur_degree.empty())
    {
        degree = stoi(cur_degree);
        cur_degree.clear();
    }
    //Если знак ^ не был встречен, то введён был многочлен
    //1-й степени, потому переменная degree проинициализирована единицей
    return degree;
}
//Функция, реализующая аналитический ввод многочлена
void read_polynomial(vector <long double>& coefficients,
    string polynomial, int& degree)
{
    //Определим степень многочлена
    degree = find_degree(polynomial);

    //В вектор coefficients запишу все коэффициенты
    //многочлена, включая свободный член
    coefficients.resize(degree + 1, 0);

    //Из строки выделим подстроки, содержащие "x";
    //И свободный член, если он есть
    vector <vector <char>> all_substring;
    vector <char> substring;
    int pos_prev = -1; //позиция предыдущего знака разделителя

    for (int i = 0; i < (int)polynomial.length(); ++i)
    {
        //встречаем знак-разделитель ==> делаем срез
        if (polynomial[i] == '+' || polynomial[i] == '-')
        {
            //если встретили самую первую подстроку,
            //то делаем срез от 0 позиции до знака разделителя
            if (pos_prev == -1)
            {
                for (int j = pos_prev + 1; j < i; ++j)
                {
                    substring.push_back(polynomial[j]);
                }
            }
            //если строка не является первой, то делаем срез
            //от знака последнего разделителя до текущего
            else
            {
                //если коэффициент с минусом, то его тоже запишем
                if (polynomial[pos_prev] == '-')
                    pos_prev -= 1;
                for (int j = pos_prev + 1; j < i; ++j)
                {
                    substring.push_back(polynomial[j]);
                }
            }
            pos_prev = i;
            //если самый первый символ минус, то вектор substring останется
            //пустым, поэтому записывать его не будем
            if (i != 0)
                all_substring.push_back(substring);
            substring.clear();
        }
    }
    //проверяем часть после последнего знака разделителя
    //если разделитель "-", то его записываем
    if (polynomial[pos_prev] == '-')
        pos_prev--;
    for (int i = pos_prev + 1; i < (int)polynomial.length(); ++i)
    {
        substring.push_back(polynomial[i]);
    }
    //в вектор all_substring сохраним подстроку
    all_substring.push_back(substring);
    substring.clear();

    //Проверяем каждый одночлен
    string degree_sub; //строка, содержащая степень
    string coefficient_sub; //строка, содержащая коэффициент
    int cur_degree; //степени при одночлене
    int curr_coefficient; //коэффициент при одночлене
    int flag = 0; //"0" - подстрока не содержит x, иначе "1"
    int pos_curr = 0; //позиция коэффициента при
                //одночлене в векторе coefficients
    int len = 0; //длина коэффициента (кол-во символов)

    //Из каждой подстроки получим степень и коэффициент
    for (int i = 0; i < (int)all_substring.size(); ++i)
    {
        flag = 0;
        pos_curr = 0;
        for (int j = 0; j < (int)all_substring[i].size(); ++j)
        {
            //встретили x ==> рассматриваем одночлен
            if (all_substring[i][j] == 'x')
            {
                flag = 1;

                //значит многочлен заканчивается
                //на одночлен первой степени
                if (j == all_substring[i].size() - 1)
                {
                    //проверяем есть минус в начале
                    if (all_substring[i][0] == '-')
                        pos_curr = 1;
                    else
                        pos_curr = 0;
                    //Получим коэффициент
                    //Если коэффициент = 1, то длина одночлена 1
                    if (all_substring[i].size() == 1)
                    {
                        curr_coefficient = 1;
                    }
                    //Если коэффициент = -1, то длина 2 и первый символ "-"
                    else if (all_substring[i].size() == 2 &&
                        all_substring[i][0] == '-')
                    {
                        curr_coefficient = -1;
                    }
                    //Если коэффициент отличен от единицы
                    else
                    {
                        //Запишем его в отдельную строку
                        for (int st = pos_curr; st < j; st++)
                        {
                            coefficient_sub.push_back(all_substring[i][st]);
                        }
                        //Переводим в целое число
                        curr_coefficient = stoi(coefficient_sub);
                        //Учитываем знак
                        if (pos_curr == 1)
                            curr_coefficient *= -1;
                    }

                    //Одночлен первой степени ==> записываем
                    //в соответствующую позицию с конца
                    pos_curr = degree - 1;
                    coefficients[pos_curr] = curr_coefficient;

                }
                //Если одночлен степени >=2
                else
                {
                    //Выделим степень при одночлене
                    pos_curr = j + 2;
                    //Запишем её в отдельную строку
                    for (int st = pos_curr; st < (int)all_substring[i].size(); st++)
                    {
                        degree_sub.push_back(all_substring[i][st]);
                    }
                    //Переведём степень в целое число
                    cur_degree = stoi(degree_sub);
                    //Получим длину коэффициента при одночлене
                    len = all_substring[i].size() - degree_sub.size() - 2;
                    //Одночлен вида x^k ==> коэффициент = 1
                    if (len == 0)
                    {
                        curr_coefficient = 1;
                    }
                    //Одночлен вида -x^k или nx^k
                    else if (len == 1)
                    {
                        //Первый символ "-" ==> коэффициент = -1
                        if (all_substring[i][0] == '-')
                        {
                            curr_coefficient = -1;
                        }
                        //Одночлен вида nx^k ==> коэффициент = n
                        else
                        {
                            //Переводим в целое число
                            curr_coefficient = all_substring[i][0] - '0';
                        }
                    }
                    //Одночлен вида -n..m^k или n..m^k
                    else
                    {
                        //Проверяем знак
                        if (all_substring[i][0] == '-')
                            pos_curr = 1;
                        else
                            pos_curr = 0;
                        //Выделим коэффициент при одночлене
                        for (int st = pos_curr; st < j; st++)
                        {
                            coefficient_sub.push_back(all_substring[i][st]);
                        }
                        //Переведём его в целое число
                        curr_coefficient = stoi(coefficient_sub);
                        //Если коэффициент отрицательный, домножим
                        //на -1
                        if (pos_curr == 1)
                        {
                            curr_coefficient *= -1;
                        }
                    }
                    //Запишем коэффициент в вектор
                    pos_curr = degree - cur_degree;
                    coefficients[pos_curr] = curr_coefficient;
                }
            }
        }
        //"x" не был встречен ==> подстрока - свободный член
        if (flag == 0)
        {
            //Проверяем минус
            if (all_substring[i][0] == '-')
            {
                pos_curr = 1;
            }
            //Получаем значение свободного члена
            for (int st = pos_curr; st < (int)all_substring[i].size(); st++)
            {
                coefficient_sub.push_back(all_substring[i][st]);
            }
            //Переводим в целое число
            curr_coefficient = stoi(coefficient_sub);
            //добавляем минус, если был
            if (pos_curr == 1)
            {
                curr_coefficient *= -1;
            }
            //Записываем его в вектор
            pos_curr = degree;
            coefficients[pos_curr] = curr_coefficient;

        }
        coefficient_sub.clear();
        degree_sub.clear();
    }
}
//Функция, выписывающая многочлен в виде ax^n+..+bx^m+...+c
void output_polynomial(vector <long double> coefficients, int degree)
{
    for (int i = 0; i < (int)coefficients.size(); i++)
    {
        //коэффициент положителен и не первый - между коэффициентами "+"
        if ((coefficients[i] > 0) && (i != 0))
            cout << "+";
        //коэффициент не нулевой ==> выписываем его
        if (coefficients[i] != 0)
        {
            //степень одночлена >=1 и коэффициент не единица - выписываем его
            if (!((coefficients[i]) == 1 && degree >= 1))
            {
                //если коэффициент = -1, проверяем степень
                if (coefficients[i] == -1)
                {
                    //у свободного члена выписываем коэффициент (-1)
                    if (degree == 0)
                        cout << coefficients[i];
                    //у одночлена степени >=1 выписываем "-" (без 1)
                    else
                        cout << "-";
                }
                else
                    //если коэффициент != -1, то выписываем коэффициент
                    cout << coefficients[i];
            }
            //одночлен первой степени ==> выписываем без степени
            if (degree == 1)
                cout << "x";
            //степень больше 1 ==> выписываем со степенью
            if (degree > 1)
                cout << "x^" << degree;
        }
        degree--;
    }
}
//Функция, реализующая деление многочлена на многочлен столбиком
void division(vector <long double>& f, //первый многочлен
    vector <long double>& g, //второй многочлен
    vector <long double>& result_div, //результат деления
    long double& degree_f, //степень первого многочлена
    long double& degree_g, //степень второго многочлена
    long double size) //размер вектора, содержащего коэффициенты
{
    vector <long double> mod(size);
    long double d = 0, s = 0;
    long double new_degree = 0, j = 0;
    vector <long double> deductible(size);

    //Вычислим коэффициент и позицию в векторе,
    //содержащем частное от деления многочлена f на g
    d = f[0] / g[0];
    s = (size - (degree_f - degree_g)) - 1;
    result_div[s] = d;
    //Сформируем многочлен, который будем вычитать из f
    for (int i = 0; i < size; i++)
    {
        deductible[i] = d * g[i];
    }
    //Вычислим остаток
    for (int i = 0; i < size; i++)
    {
        //В остатке получаем 0 ==> изменяем степень
        if ((mod[0] == 0) && ((f[i] - deductible[i]) == 0))
        {
            //Степень остатка != 0 ==> вычитаем 1
            if (new_degree != 0)
                new_degree -= 1;
            //Степень остатка == 0 ==> степень первого минус 1
            else
                new_degree = degree_f - 1;

        }
        //В остатке не получаем 0 ==> записываем разность в остаток
        else
        {
            mod[j++] = f[i] - deductible[i];
        }
    }
    //В вектор f записываем остаток от деления
    for (int i = 0; i < size; i++)
    {
        f[i] = mod[i];
    }
    //Степень многочлена f - степень остатка
    degree_f = new_degree;
    //Степень остатка >= степени g ==> делим остаток на g
    if (degree_f >= degree_g)
    {
        division(f, g, result_div, degree_f, degree_g, size);
    }

}
//Реализует поиск наибольшего общего делителя многочленов НОД(f,g)
int nod(vector <long double>& f, //первый многочлен
    vector <long double>& g, //второй многочлен
    vector <long double>& result_div, //результат деления f на g
    long double& degree_f, long double& degree_g, //степени многочленов
    long double size) //размер вектора, содержащего коэффициенты
{
    //Делим многочлен f на g
    division(f, g, result_div, degree_f, degree_g, size);
    //Степень остатка = 0 ==> считаем количество нулей
    if (degree_f == 0)
    {
        int cnt = 0;
        for (int i = 0; i < size; i++)
        {
            if (f[i] == 0)
            {
                cnt++;
            }
        }
        //Количество нулей = размеру вектора ==> НОД(f,g) != 1
        if (cnt == size)
            return 1;
        //Количество нулей != размеру вектора ==> НОД(f,g) == 1
        else
            return -1;
    }
    //Степень остатка < 0 ==> НОД(f,g) == 1
    if (degree_f < 0)
        return -1;
    //Обнуляем вектор, содержащий частное
    for (int i = 0; i < size; i++)
    {
        result_div[i] = 0;
    }
    //Степень остатка <= степени g - делим g на f
    if (degree_f <= degree_g)
        nod(g, f, result_div, degree_g, degree_f, size);
    //Степень g <= степень остатка - делим остаток на g
    else
        nod(f, g, result_div, degree_f, degree_g, size);
}
//Возвращает первый член ряда Штурма
void find_first(vector <long double>& f0, //первый член ряда Штурма
    vector <long double>& f, //исходный многочлен
    vector <long double>& f_copy, //копия многочлена f
    vector <long double>& g_copy, //копия производной
    vector <long double>& result_div, //результат деления f на g
    long double degree_f, long double degree_g, //степени многочлена
    long double size, long double& res_st)
{
    //Считаем НОД(f,f')
    int flag = nod(f_copy, g_copy, result_div, degree_f, degree_g, size);
    //Если flag == -1, то НОД(f,f') == 1
    if (flag == -1)
    {
        //Первый член ряда Штурма - исходный многочлен
        for (int i = 0; i < size; i++)
        {
            f0.push_back(f[i]);
            res_st = size - 1;
        }
    }
    //Если flag != -1, то НОД(f,f') != 1
    else if (flag == 1)
    {
        //Степень остатка = 0, g_copy содержит НОД
        if (degree_f == 0)
        {
            res_st = degree_g;
            //Обнуляем вектор, содержащий частное от деления
            for (int i = 0; i < size; i++)
            {
                result_div[i] = 0;
            }
            //Делим исходный многочлен на g_copy (НОД)
            division(f, g_copy, result_div, degree_f, degree_g, size);
            res_st = degree_f;
        }
        //Степень остатка != 0, f_copy содержит НОД
        else
        {
            res_st = degree_f;
            //Обнуляем вектор, содержащий частное от деления
            for (int i = 0; i < size; i++)
            {
                result_div[i] = 0;
            }
            //Делим исходный многочлен на f_copy
            degree_g = size - 1;
            division(f, f_copy, result_div, degree_g, degree_f, size);
            res_st = degree_g;
        }
        //Первый член ряда Штурма - частное от деления, записываем
        //его в вектор f0
        for (int i = 0; i < size; i++)
        {
            if (!(f0.size() == 0 && result_div[i] == 0))
            {
                f0.push_back(result_div[i]);
            }
        }
    }
}
//Вычисляет производную f'(x) многочлена f(x)
void find_derivative(vector <long double> f_copy, //копия многочлена f(x)
    vector <long double>& derivative, //производная f'(x)
    long double size, long double degree)
{
    long double d;
    //если f(x)=mx^k, то f'(x)=m*kx^(k-1)
    for (int i = 0; i < size; i++)
    {
        d = f_copy[i] * (degree - i);
        derivative[i] = d;
    }
}
//Определяет степень многочлена по вектору, содержащему коэффициенты
long double find_st(vector <long double> f, long double size)
{
    long double degree = 0;
    for (int i = size - 1; i >= 0; --i)
    {
        //Коэффициент != 0 и степень не была определена
                                    //==> нашли степень
        if (f[i] != abs(0) && degree == 0)
        {
            degree = i;
            break;
        }
    }
    return degree;
}
//Считает значение функции в точке x - f(x)
long double find_result(vector <long double> f, long double degree,
    long double size, long double x)
{
    long double result = 0;
    for (int i = 0; i < size; i++)
    {
        //Коэффициент != 0 ==> вычисляем значение
        if (f[i] != 0)
        {
            result += f[i] * powl(x, degree);
        }
        degree -= 1;
    }
    return result;
}
//Находит корень на отрезке [a,b] многочлена f
long double find_root(vector <long double> f, long double a, long double b,
    long double degree, long double size)
{
    long double n = 1000, c, result1, result2, result;

    for (int i = 0; i < n; i++)
    {
        //Считаем значение многочлена в точках a и c
        c = (a + b) / 2.0;
        result1 = find_result(f, degree, size, a);
        result2 = find_result(f, degree, size, c);
        //Результаты отличаются по знакам ==>
                                   //корень лежит в [a,c]
        if (result1 * result2 < 0)
        {
            b = c;
        }
        //Результаты не отличаются по знакам ==>
                                     //корень лежит в [c,b]
        else
        {
            a = c;
        }
    }
    //Возвращаем корень
    return (a + b) / 2.0;
}
int main()
{
    setlocale(0, "");

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    string polynomial; //многочлен, который вводит пользователь
    vector <long double> coefficients; //содержит коэффициенты многочлена
    int degree; //степень введённого многочлена
    int size; //размер вектора, содержащего коэффициенты многочлена
    int parametr; //параметр точности аппроксимации

    cout << "Введите многочлен:\n";
    getline(cin, polynomial);

    cout << "\nВведите параметр точности аппроксимации:\n";
    cin >> parametr;

    //Считаем все коэффициенты в вектор coefficients
    read_polynomial(coefficients, polynomial, degree);
    size = degree + 1;

    long double d, res_st = 0, st1, st2;
    int nomer1, nomer2, s1, s2;
    vector <long double> f_copy(size);
    vector <long double> g_copy(size);
    vector <long double> result_div(size);
    vector <long double> derivative(size);
    vector <long double> f0;
    vector <vector <long double>> r;

    //Создадим две копии вектора, содержащего коэффициенты
    for (int i = 0; i < size; i++)
    {
        f_copy[i] = coefficients[i];
        g_copy[i] = coefficients[i];
    }

    //Найдём производную исходного многочлена - f'(x)
    s1 = degree;
    s2 = (int)degree - 1;
    nomer1 = 0, nomer2 = 1;
    find_derivative(f_copy, derivative, size, s1);
    //Запишем производную в вектор g_copy
    for (int i = 0; i < size; i++)
    {
        g_copy[i] = derivative[i];
    }

    //Находим НОД производной и многочлена НОД(f'(x),f(x))
    //Получим первый член ряда Штурма
    find_first(f0, coefficients, f_copy, g_copy, result_div, s1, s2, size, res_st);
    //Добавили его в ряд
    r.push_back(f0);
    //Получим второй член ряда Штурма - f'(0) -
    //производная первого
    for (int i = 0; i < size; i++)
    {
        f_copy[i] = f0[i];
        derivative[i] = 0;
    }
    find_derivative(f_copy, derivative, size, res_st);
    //Добавим ее в ряд
    r.push_back(derivative);
    //Каждый следующий член ряда остаток от длеения f(n-2) члена ряда,
    //взятый с противоположным знаком на f(n-1) член ряда
    st1 = find_st(r[0], size);
    st2 = find_st(r[1], size);
    for (int i = 0; i < size; i++)
    {
        f_copy[i] = -(r[nomer1][i]);
        g_copy[i] = r[nomer2][i];
        result_div[i] = 0;
    }
    //Поделим f(n-2) член ряда на f(n-1)
    division(f_copy, g_copy, result_div, st1, st2, size);
    //Степень остатка = 0 - добавляем в ряд вектор,
    //содержащий одну "1", и остальные "0"
    if (st1 == 0)
    {
        vector <long double> e;
        e.push_back(1);
        for (int i = 0; i < size - 1; i++)
        {
            e.push_back(0);
        }
        r.push_back(e);
    }
    //Пока степень остатка != 0 - делим f(n-2) член ряда
    //на f(n-1)
    else
    {
        while (st1 != 0)
        {
            //Степень остатка = 0 - последний член ряда получен
            if (st1 < 0)
                break;
            r.push_back(f_copy);

            nomer1++;
            nomer2++;

            //Меняем значения степеней, чтобы st1 была максимальной
            d = st1;
            st1 = st2;
            st2 = d;

            //Каждый следующий член ряда остаток от деления f(n-2) члена ряда
            //на f(n-1)
            for (int i = 0; i < size; i++)
            {
                f_copy[i] = -(r[nomer1][i]);
                g_copy[i] = r[nomer2][i];
                result_div[i] = 0;
            }
            //Делим f(n-2) член ряда на f(n-1)
            division(f_copy, g_copy, result_div, st1, st2, size);

        }
        //Степень остатка = 0 - последний член ряда получен
        if (st1 == 0)
        {
            vector <long double> e;
            e.push_back(1);
            for (int i = 0; i < size - 1; i++)
            {
                e.push_back(0);
            }
            r.push_back(e);
        }
    }

    //Выпишем ряд Штурма
    cout << "\nРяд Штурма:\n";
    for (int i = 0; i < (int)r.size(); i++)
    {
        cout << "f" << "(" << i << ") = ";
        //Определяем степень
        res_st = find_st(r[i], size);
        //Выводим член ряда
        output_polynomial(r[i], res_st);
        cout << "\n";
    }

    //Найдём диапазон поиска корней
    long double diap = fabs((coefficients[1] / coefficients[0]));
    for (int i = 2; i < size; i++)
    {
        d = fabs(coefficients[i] / coefficients[0]);
        diap = max(diap, d);
    }
    diap += 1;

    //Найдём все рациональные корни из диапазона[-diap,diap]
    double x = -diap, y = diap, left = 0, right = 0, st = 0, c = 0, result = 0, root = 0;
    set <long double> zn;
    set <long double> all_root;
    //Сначала реализуем поиск справа налево: для каждой позиции справа
    //подбирается подходящая слева
    for (int i = y; i >= x; --i)
    {
        left = x;
        right = i;
        c = 0;
        int cnt1 = 0;
        vector <int> zn1;
        //Считаем количество корней при x = right = i
        for (int j = 0; j < r.size(); j++)
        {
            //Определяем степень многочлена ряда
            st = find_st(r[j], size);
            //Определяем значение при x = i = right;
            result = find_result(r[j], st, size, i);
            //Результат < 0 ==> добавляем 0
            if (result < 0)
                zn1.push_back(0);
            //Результат >=0 ==> добавляем 1
            else
                zn1.push_back(1);
        }
        //Считаем количество корней
        for (int j = 1; j < (int)zn1.size(); j++)
        {
            //Элементы различаются (01 / 10)
            //существует корень
            if (zn1[j - 1] != zn1[j])
            {
                cnt1++;
            }
        }
        //Для позиции i = right подбираем подходящую слева
        while (i - left > 0)
        {
            c = (i + left) / 2.0;
            vector <int> zn2;
            int cnt2 = 0;
            //Считаем количество корней при x = c
            for (int j = 0; j < r.size(); j++)
            {
                //Определяем степень многочлена ряда
                st = find_st(r[j], size);
                //Определяем значение при x = c;
                result = find_result(r[j], st, size, c);
                //Результат < 0 ==> добавляем 0
                if (result < 0)
                    zn2.push_back(0);
                //Результат >=0 ==> добавляем 1
                else
                    zn2.push_back(1);
            }
            //Считаем количество корней
            for (int j = 1; j < (int)zn2.size(); j++)
            {
                //Элементы различаются (01 / 10)
                //существует корень
                if (zn2[j - 1] != zn2[j])
                {
                    cnt2++;
                }
            }
            //разница между позициями = 1 ==> на диапазоне есть корень
            if (abs(cnt2 - cnt1) == 1)
            {
                //Проверяем, был ли получен такой корень
                long double root_n = 0;
                root = find_root(coefficients, i, c, degree, size);
                if (root >= 0)
                {
                    root_n = (long double)(round(root * powl(10, parametr))) / powl(10, parametr);
                }
                else
                {
                    root_n = (long double)(round(-root * powl(10, parametr))) / powl(10, parametr);
                }
                //Если корень ещё не был получен, запишем его в вектор
                //содержащий все корни
                int flag = 0;
                for (auto x : all_root)
                {
                    if (x == root_n)
                    {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0)
                {
                    zn.insert(root);
                    all_root.insert(root_n);
                }
                break;
            }
            //разница между позициями != 1, рассматриваем диапазон (c,right)
            else
            {
                left = c;
            }
        }

    }
    //Реализуем поиск слева направо: для каждой позиции слева
    //подбирается подходящая справа
    for (int i = x; i <= y; i++)
    {
        left = i;
        right = y;
        c = 0;
        int cnt1 = 0;
        vector <int> zn1;
        //Считаем количество корней при x = left = i
        for (int j = 0; j < r.size(); j++)
        {
            //Определяем степень многочлена ряда
            st = find_st(r[j], size);
            //Определяем значение при x = i = left;
            result = find_result(r[j], st, size, i);
            //Результат < 0 ==> добавляем 0
            if (result < 0)
                zn1.push_back(0);
            //Результат >= 0 ==> добавляем 1
            else
                zn1.push_back(1);
        }
        //Считаем количество корней
        for (int j = 1; j < (int)zn1.size(); j++)
        {
            //Элементы различаются (01 / 10)
            //существует корень
            if (zn1[j - 1] != zn1[j])
            {
                cnt1++;
            }
        }
        //Для позиции i = left подбираем подходящую справа
        while (right - i > 0)
        {
            c = (i + right) / 2.0;
            vector <int> zn2;
            int cnt2 = 0;
            //Считаем количество корней при x = c
            for (int j = 0; j < r.size(); j++)
            {
                //Определяем степень многочлена ряда
                st = find_st(r[j], size);
                //Определяем значение при x = i = c
                result = find_result(r[j], st, size, c);
                //Результат < 0 ==> добавляем 0
                if (result < 0)
                    zn2.push_back(0);
                //Результат >= 0 ==> добавляем 1
                else
                    zn2.push_back(1);
            }
            //Считаем количество корней
            for (int j = 1; j < (int)zn2.size(); j++)
            {
                //Элементы различаются (01 / 10)
                //существует корень
                if (zn2[j - 1] != zn2[j])
                {
                    cnt2++;
                }
            }
            //разница между позициями = 1 ==> на диапазоне есть корень
            if (abs(cnt1 - cnt2) == 1)
            {
                //Проверяем, был ли получен такой корень
                long double root_n = 0;
                root = find_root(coefficients, i, c, degree, size);
                if (root >= 0)
                {
                    root_n = (long double)(round(root * powl(10, parametr))) / powl(10, parametr);
                }
                else
                {
                    root_n = (long double)(round(-root * powl(10, parametr))) / powl(10, parametr);
                }
                //Если корень ещё не был получен, запишем его в вектор
                //содержащий все корни
                int flag = 0;
                for (auto x : all_root)
                {
                    if (x == root_n)
                    {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 0)
                {
                    zn.insert(root);
                    all_root.insert(root_n);
                }
                break;
            }
            //разница между позициями != 1, рассматриваем диапазон (i,c)
            else
            {
                right = c;
            }
        }

    }

    //Выведем действительные корни
    cout << "\nЗначения действительных корней:\n";
    int pos = 1;
    for (auto x : zn)
    {
        cout << fixed;
        cout << setprecision(parametr);
        cout << "x" << pos << " = " << x << "\n";
        pos++;
    }

    return 0;
}
