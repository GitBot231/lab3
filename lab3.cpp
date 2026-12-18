#include <iostream>
#include <fstream>
#include <windows.h>
#include <chrono>
using namespace std;

bool isGreater(const char a[21], const char b[21]) {
    int k = 0;
    while (a[k] != '\0' && b[k] != '\0' && a[k] == b[k]) {
        k++;
    }
    return static_cast<unsigned char>(a[k]) > static_cast<unsigned char>(b[k]);
}

void swapWords(char a[21], char b[21]){
    for (int k = 0; k < 21; k++){
        char temp = a[k];
        a[k] = b[k];
        b[k] = temp;
    }
}

int main(){
SetConsoleCP(CP_UTF8);
SetConsoleOutputCP(CP_UTF8);
SetConsoleOutputCP(CP_UTF8);

ifstream file("lab3.txt");
    
if (!file.is_open()){
    cerr << "Ошибка открытия файла!" << endl;
    return 1;
    }
/// 50 для слов, 1 для \0 и 20 для букв
char words [50][21];
int count = 0;
int char_len = 0;
int byte_len = 0;
char ch;
char raw_text [2000];
int raw_len = 0;
while (file.get(ch)){
    if (raw_len < 1999){
        raw_text[raw_len] = ch;
        raw_len ++;
    }
    if (ch == '.'){
        if (file.peek() == '.' ){
            while (file.peek() == '.'){
                file.get(ch);
                if (raw_len < 1999){
                    raw_text[raw_len] = ch; 
                    raw_len++;
                }
            }   
            if (byte_len > 0){
                words[count][byte_len] = '\0';
                count++;
                byte_len = 0;
                char_len = 0;
            }
            if (count == 50){
                break;
            }
            continue;
        }else{
            if (byte_len > 0 && count < 50){
                words[count][byte_len] = '\0';
                count ++;
            }
            break;
        }
    }
    if (ch == '\t' || ch == '\r' || ch == '\n' || ch == ' ' || ch == '?' || ch == '!' || ch == '-' || ch == ';' || ch == ',' || ch == ':'){
        if (byte_len > 0){
            words[count][byte_len] = '\0';
            count ++;
            byte_len = 0;
            char_len = 0;
            if (count == 50){
                break;
            }
        }
    }else{
/// 0xC0 == 11000000, 0x80 == 10000000
        bool is_new_char = ((static_cast<unsigned char>(ch) & 0xC0) != 0x80);

        if (is_new_char){
            if (char_len < 10){
                char_len ++;
                words[count][byte_len] = ch;
                byte_len ++;
            }else{
                char_len = 11;
            }

        }else{
            if (char_len <= 10 && byte_len < 20){
                words[count][byte_len] = ch;
                byte_len ++;
            }
        }
    }
}
raw_text[raw_len] = '\0';
file.close();

char clean_text[2000];
int clean_len = 0;
bool new_word = true;
for (int i = 0; raw_text[i] != '\0'; i++){
    unsigned char b1 = raw_text[i];
    unsigned char b2 = raw_text[i+1];
    char c = raw_text[i];
    if (raw_text[i] == ' ' || raw_text[i] == '\t' || raw_text[i] == '\n' || raw_text[i] == '\r'){
        new_word = true;
        if (clean_len > 0 && raw_text[i] == ' ' && clean_text[clean_len-1]!= ' '){
            clean_text[clean_len] = raw_text[i];
            clean_len ++;
        }
    }else if (raw_text[i] == '?' || raw_text[i] == '!' || raw_text[i] == '-' || raw_text[i] == ';' || raw_text[i] == ',' || raw_text[i] == ':'){
        if (i > 0 && clean_len > 0){
            if(raw_text[i] != raw_text[i-1]){
                clean_text[clean_len] = raw_text[i];
                clean_len ++;
                new_word = true;
            }
        }
    }else if (raw_text[i] == '.' && raw_text[i+1] == '.' && raw_text[i+2] == '.'){
        clean_text[clean_len] = raw_text[i]; 
        clean_text[clean_len + 1] = raw_text[i + 1]; 
        clean_text[clean_len + 2] = raw_text[i + 2];
        i += 2;
        clean_len += 3;
        new_word = true;
    }else if (raw_text[i] == '.' && raw_text[i+1] != '.' && raw_text[i+2] != '.'){
        if (i > 0 && clean_len > 0){
            if (raw_text[i-1] != ' '){
                clean_text[clean_len] = raw_text[i];
                clean_len ++; 
            }
            else if(raw_text[i-1] == ' '){
                clean_text[clean_len-1] = raw_text[i];
            }
        }
        break;
    }else if (new_word == true){
        if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xBF){
            b2 = b2 - 32;
        }else if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F){
            b1 = 0xD0;
            b2 = b2 + 32;
        }else if (b1 == 0xD1 && b2 == 0x91){
            b1 = 0xD0;
            b2 = 0x81;
        }
        if (b1 == 0xD0 || b1 == 0xD1){
            clean_text[clean_len] = b1;
            clean_text[clean_len + 1] = b2;
            clean_len += 2;
            i ++;
            new_word = false;
        }else if (c >= 'a' && c <= 'z'){
            clean_text[clean_len] = raw_text[i] - 32;
            clean_len ++;
            new_word = false;
        }else { clean_text[clean_len++] = c; new_word = false;}
    }else if (new_word == false){
        if (b1 == 0xD0 && b2 >= 0x90 && b2 <= 0x9F){
            b2 = b2 + 32;
        }else if (b1 == 0xD0 && b2 >= 0xA0 && b2 <= 0xAF){
            b2 = b2 - 32;
            b1 = 0xD1;   
        }else if (b1 == 0xD0 && b2 == 0x81){
            b1 = 0xD1;
            b2 = 0x91;
        }
        if (b1 == 0xD0 || b1 == 0xD1){
            clean_text[clean_len] = b1;
            clean_text[clean_len + 1] = b2;
            clean_len += 2;
            i ++;
            new_word = false;
        }else if (c >= 'A' && c <= 'Z'){
            clean_text[clean_len] = raw_text[i] + 32;
            clean_len ++;
        }else { clean_text[clean_len++] = c;}
    }
}
clean_text[clean_len] = '\0';
int choice = -1;
    while (choice != 0){
         cout << "\n================ МЕНЮ ================\n";
        cout << "1. Вывести отредактированный текст\n";
        cout << "2. Выборка слов\n";
        cout << "3. Преобразование слов\n";
        cout << "4. Поиск подстроки\n";
        cout << "5. Удаление дубликатов слов\n";
        cout << "0. Выход\n";
        cout << "Выберите пункт: ";
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nОшибка: нужно ввести цифру от 0 до 4!\n";
            system("pause");
            continue;
        }
        cin.ignore(10000, '\n');
        cout << endl;
        cout << endl;

        switch (choice) {
            case 1: {
                cout << clean_text << endl;
                break;
            }
            case 2: {
                // Обратный порядок
                cout << "Обратный порядок:" << endl;
                for (int i = count-1; i >= 0; i-- ){
                    cout << words[i] << endl;   
                }
                // Вывести слова последовательности в алфавитном порядке.
                char sorted[50][21];
                for (int i = 0; i < count; i++){
                    for (int k = 0; k < 21; k++){
                        sorted[i][k] = words[i][k];
                    }

                }
                for (int i = 0; i < count - 1; i++) {
                    for (int j = 0; j < count - 1 - i; j++){
                        if (isGreater(sorted[j], sorted[j + 1])){
                            swapWords(sorted[j], sorted[j +1 ]);
                        }
                    }
                }
                cout << endl;
                cout << "Алфавитный порядок:\n"; 
                for (int i = 0; i < count; i++) {
                    cout << sorted[i] << endl;
                }
                // Вывести сначала все слова, содержащие только буквы, затем — только цифры, затем — и буквы, и цифры. (вместо 3.3 и 3.6)
                bool has_digit_words[50];
                bool has_letter_words[50];

                for (int i = 0; i < count; i++){
                    bool has_digit = false;
                    bool has_letter = false;
                        for (int j = 0; words[i][j] != '\0'; j++){
                            if (words[i][j] >= '0' && words[i][j] <= '9'){
                                has_digit = true;
                            }else{ 
                                has_letter = true;
                            }
                        }
                    has_digit_words[i] = has_digit;
                    has_letter_words[i] = has_letter;
                }
                cout << endl;
                cout << "Только буквы:" << endl;
                for (int i = 0; i < count; i++){
                    if (!has_digit_words[i]) cout << words[i] << endl;
                } 
                cout << endl;
                cout << "Только цифры:" << endl;
                for (int i = 0; i < count; i++){
                    if (!has_letter_words[i]) cout << words[i] << endl;
                }
                cout << endl;
                cout << "Цифры и буквы:" << endl;
                for (int i = 0; i < count; i++){
                    if (has_digit_words[i] && has_letter_words[i]) cout << words[i] << endl;
                }
                // Вывести только те слова, в которых встречаются одинаковые буквы
                cout << endl;
                cout << "Слова с одинаковыми буквами:" << endl;
                for (int i = 0; i < count; i++) {
                    bool has_same = false;

                    for (int j = 0; words[i][j] != '\0'; j++) {
                        if (words[i][j] >= '0' && words[i][j] <= '9') continue;
                        unsigned char b1 = words[i][j];
                        if (b1 == 0xD0 || b1 == 0xD1) {
                            for (int k = j + 2; words[i][k] != '\0'; k++) {
                                if (words[i][j] == words[i][k] && words[i][j + 1] == words[i][k + 1]) {
                                    has_same = true;
                                    break;
                                }
                            }
                            j++;
                        } 
                        else {
                            for (int k = j + 1; words[i][k] != '\0'; k++) {
                                if (words[i][j] == words[i][k]) {
                                    has_same = true;
                                    break;
                                }
                            }
                        }

                        if (has_same) break;
                    }

                    if (has_same) cout << words[i] << endl;
                }

                //Вывести только те слова, в которых первая буква встречается ещё раз
                cout << endl;
                cout << "Первая буква встречается ещё раз:" << endl;
                for (int i = 0; i < count; i++) {
                    if (words[i][0] >= '0' && words[i][0] <= '9') continue;
                    bool first_repeats = false;
                    unsigned char b1 = words[i][0];
                    if (b1 == 0xD0 || b1 == 0xD1) {
                        for (int k = 2; words[i][k] != '\0'; k++) {
                            if (words[i][0] == words[i][k] && words[i][1] == words[i][k + 1]) {
                                first_repeats = true;
                                break;
                            }
                        }
                    } 
                    else {
                        for (int k = 1; words[i][k] != '\0'; k++) {
                            if (words[i][0] == words[i][k]) {
                                first_repeats = true;
                                break;
                            }
                        }
                    }

                    if (first_repeats) cout << words[i] << endl;
                }
                break;
            }

            case 3: {
                cout << "Первая буква прописная:" << endl;
                for (int i = 0; i < count; i++) {
                    unsigned char b1 = words[i][0];
                    unsigned char b2 = words[i][1];
                    if (b1 == 0xD0 || b1 == 0xD1) {
                        if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xBF) b2 -= 32;
                        else if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F) { b1 = 0xD0; b2 += 32; }
                        else if (b1 == 0xD1 && b2 == 0x91) { b1 = 0xD0; b2 = 0x81; }
                        cout << static_cast<char>(b1) << static_cast<char>(b2) << &words[i][2] << endl;
                    } else if (words[i][0] >= 'a' && words[i][0] <= 'z') {
                        cout << static_cast<char>(words[i][0] - 32) << &words[i][1] << endl;
                    } else {
                        cout << words[i] << endl;
                    }
                }

                cout << endl << "Количество символов в каждом слове:" << endl;
                for (int i = 0; i < count; i++) {
                    int len = 0;
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        if ((static_cast<unsigned char>(words[i][j]) & 0xC0) != 0x80) len++;
                    }
                    cout << words[i] << " -> " << len << endl;
                }

                char ban[50];
                cout << endl << "Введите набор символов для удаления (без пробелов): ";
                cin >> ban;
                cout << "После удаления:" << endl;
                for (int i = 0; i < count; i++) {
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        unsigned char b1 = words[i][j];
                        bool skip = false;
                        if (b1 == 0xD0 || b1 == 0xD1) {
                            for (int k = 0; ban[k] != '\0'; k++) {
                                if (ban[k] == words[i][j] && ban[k + 1] == words[i][j + 1]) {
                                    skip = true;
                                    break;
                                }
                            }
                            if (!skip) cout << words[i][j] << words[i][j + 1];
                            j++;
                        } else {
                            for (int k = 0; ban[k] != '\0'; k++) {
                                if (ban[k] == words[i][j]) {
                                    skip = true;
                                    break;
                                }
                            }
                            if (!skip) cout << words[i][j];
                        }
                    }
                    cout << endl;
                }

                cout << endl << "Замена цифр (1->a ... 9->i):" << endl;
                for (int i = 0; i < count; i++) {
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        char c = words[i][j];
                        if (c >= '1' && c <= '9') cout << static_cast<char>(c - '1' + 'a');
                        else cout << c;
                    }
                    cout << endl;
                }

                cout << endl << "Цифры в конец слова:" << endl;
                for (int i = 0; i < count; i++) {
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        if (!(words[i][j] >= '0' && words[i][j] <= '9')) cout << words[i][j];
                    }
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        if (words[i][j] >= '0' && words[i][j] <= '9') cout << words[i][j];
                    }
                    cout << endl;
                }

                cout << endl << "Вертикальный вывод:" << endl;
                for (int i = 0; i < count; i++) {
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        unsigned char b1 = words[i][j];
                        if (b1 == 0xD0 || b1 == 0xD1) {
                            cout << words[i][j] << words[i][j + 1] << endl;
                            j++;
                        } else {
                            cout << words[i][j] << endl;
                        }
                    }
                    cout << endl;
                }

                cout << endl << "Вывод в колонки с выравниванием по правому краю:" << endl;
                int cols = (count > 10) ? 3 : 2;
                int col_width = 14;
                for (int i = 0; i < count; i++) {
                    int len = 0;
                    for (int j = 0; words[i][j] != '\0'; j++) {
                        if ((static_cast<unsigned char>(words[i][j]) & 0xC0) != 0x80) len++;
                    }
                    for (int s = 0; s < col_width - len; s++) cout << ' ';
                    cout << words[i];
                    if ((i + 1) % cols == 0 || i == count - 1) cout << endl;
                }
                break;
            }
                        case 4: {
                char pat[100];
                cout << "Введите подстроку для поиска (без пробелов): ";
                cin >> pat;

                int n = 0;
                while (clean_text[n] != '\0') n++;
                int m = 0;
                while (pat[m] != '\0') m++;

                if (m == 0 || m > n) {
                    cout << "Некорректная длина подстроки." << endl;
                    break;
                }

                int pos_naive[500], cnt_naive = 0;
                int pos_kmp[500], cnt_kmp = 0;
                int pos_bm[500], cnt_bm = 0;
                const int RUNS = 1000;

                auto t1 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; r++) {
                    cnt_naive = 0;
                    for (int i = 0; i <= n - m; i++) {
                        int j = 0;
                        while (j < m && clean_text[i + j] == pat[j]) j++;
                        if (j == m && cnt_naive < 500) {
                            pos_naive[cnt_naive++] = i;
                        }
                    }
                }
                auto t2 = chrono::steady_clock::now();
                double time_naive = chrono::duration<double, micro>(t2 - t1).count() / RUNS;

                auto t3 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; r++) {
                    cnt_kmp = 0;
                    int pi[100];
                    pi[0] = 0;
                    int k = 0;
                    for (int i = 1; i < m; i++) {
                        while (k > 0 && pat[k] != pat[i]) k = pi[k - 1];
                        if (pat[k] == pat[i]) k++;
                        pi[i] = k;
                    }

                    int j = 0;
                    for (int i = 0; i < n; i++) {
                        while (j > 0 && pat[j] != clean_text[i]) j = pi[j - 1];
                        if (pat[j] == clean_text[i]) j++;
                        if (j == m) {
                            if (cnt_kmp < 500) pos_kmp[cnt_kmp++] = i - m + 1;
                            j = pi[j - 1];
                        }
                    }
                }
                auto t4 = chrono::steady_clock::now();
                double time_kmp = chrono::duration<double, micro>(t4 - t3).count() / RUNS;

                auto t5 = chrono::steady_clock::now();
                for (int r = 0; r < RUNS; r++) {
                    cnt_bm = 0;
                    int bad_char[256];
                    for (int i = 0; i < 256; i++) bad_char[i] = -1;
                    for (int i = 0; i < m; i++) {
                        bad_char[static_cast<unsigned char>(pat[i])] = i;
                    }

                    int shift = 0;
                    while (shift <= n - m) {
                        int j = m - 1;
                        while (j >= 0 && pat[j] == clean_text[shift + j]) j--;

                        if (j < 0) {
                            if (cnt_bm < 500) pos_bm[cnt_bm++] = shift;
                            if (shift + m < n) {
                                int next_c = static_cast<unsigned char>(clean_text[shift + m]);
                                shift += m - bad_char[next_c];
                            } else {
                                shift += 1;
                            }
                        } else {
                            int bad_c = static_cast<unsigned char>(clean_text[shift + j]);
                            int step = j - bad_char[bad_c];
                            shift += (step > 1) ? step : 1;
                        }
                    }
                }
                auto t6 = chrono::steady_clock::now();
                double time_bm = chrono::duration<double, micro>(t6 - t5).count() / RUNS;

                cout << endl << "1. Линейный поиск (" << time_naive << " мкс): ";
                for (int i = 0; i < cnt_naive; i++) cout << pos_naive[i] << " ";
                if (cnt_naive == 0) cout << "не найдено";

                cout << endl << "2. КМП (" << time_kmp << " мкс): ";
                for (int i = 0; i < cnt_kmp; i++) cout << pos_kmp[i] << " ";
                if (cnt_kmp == 0) cout << "не найдено";

                cout << endl << "3. Бойер-Мур (" << time_bm << " мкс): ";
                for (int i = 0; i < cnt_bm; i++) cout << pos_bm[i] << " ";
                if (cnt_bm == 0) cout << "не найдено";
                cout << endl;
                break;
            }
            case 5: {
                cout << "Удаление дубликатов слов:" << endl;
                for (int i = 0; i < count; i++) {
                    bool seen = false;
                    for (int j = 0; j < i; j++) {
                        int k = 0;
                        while (words[i][k] != '\0' && words[j][k] != '\0' && words[i][k] == words[j][k]) {
                            k++;
                        }
                        if (words[i][k] == '\0' && words[j][k] == '\0') {
                            seen = true;
                            break;
                        }
                    }
                    if (!seen) {
                        cout << words[i] << endl;
                    }
                }
                break;
            }
            case 0: {
                cout << "Выход из программы.\n";
                break;
            }
            default: {
                cout << "Ошибка: пункта " << choice << " нет в меню! Введите число от 0 до 10.\n";
                break;
            }
        }
        if (choice != 0) {
        cout << endl;
        system("pause");
        }          
    }
}
    

