# Лаба 5 — Участки земли (бинарные файлы)

**Автор:** Terentii Iulian  
**Тема:** Loturi de pământ, Varianta 18  

## Что за тема

50 участков земли (loturi de pământ). У каждого: ID, имя владельца, месяц рождения, площадь в сочи. Всё хранится в бинарном файле, без массивов.

## Структура данных (lot.h)

```cpp
struct Lot {
    int id;              // номер участка (4 байта)
    char proprietar[41]; // имя владельца (41 байт: 40 символов + '\0')
    int luna_nastere;    // месяц рождения 1-12 (4 байта)
    float aria;          // площадь в сочи (4 байта)
};
```

**Размер структуры:** `sizeof(Lot)` = 52 байта

## Файлы проекта

| Файл | Что внутри |
|------|-----------|
| `main.cpp` | Главное меню, подключает actual.cpp и service.cpp |
| `actual.cpp` | Creare, Afisare, Adaugare, Modificare |
| `service.cpp` | Сортировки, среднее, списки (Lista1-5) |
| `lot.h` | Структура Lot |
| `loturi.txt` | Текстовый файл с 50 записями |
| `loturi.in` | Бинарный файл (создаётся при Creare) |

---

## Справочник по функциям работы с файлами

### fopen(filename, mode)
Открывает файл и возвращает указатель на него.

**Режимы:**
- `"r"` — read (чтение текстового файла)
- `"w"` — write (запись текстового файла, создаёт новый)
- `"rb"` — read binary (чтение бинарного файла)
- `"wb"` — write binary (запись бинарного, создаёт новый)
- `"rb+"` — read/write binary (чтение и запись существующего бинарного файла)

**Пример:**
```cpp
FILE *f = fopen("loturi.in", "rb");  // открыли для чтения
if(f == NULL) {                       // проверка: файл существует?
    cout << "Ошибка открытия!";
    return;
}
```

### fseek(file, offset, origin)
Перемещает указатель позиции в файле (как курсор).

**Параметры:**
- `file` — указатель на файл
- `offset` — смещение в байтах (может быть отрицательным)
- `origin` — точка отсчёта:

| Константа | Значение | Описание |
|-----------|----------|----------|
| `SEEK_SET` | 0 | От начала файла |
| `SEEK_CUR` | 1 | От текущей позиции |
| `SEEK_END` | 2 | От конца файла |

**Примеры:**
```cpp
// Перейти к 3-й записи (индекс 2)
fseek(f, 2 * sizeof(Lot), SEEK_SET);  // 0 + 2*52 = 104 байта от начала

// Перейти в конец файла
fseek(f, 0, SEEK_END);                // 0 байт от конца = конец файла

// Вернуться на одну запись назад
fseek(f, -sizeof(Lot), SEEK_CUR);     // -52 байта от текущей позиции
```

### ftell(file)
Возвращает текущую позицию указателя в байтах от начала файла.

**Пример:**
```cpp
fseek(f, 0, SEEK_END);           // переходим в конец
int size = ftell(f);             // узнаём размер файла в байтах
int n = size / sizeof(Lot);      // количество записей = размер / 52
```

### fread(buffer, size, count, file)
Читает данные из файла.

**Параметры:**
- `buffer` — куда записать (адрес переменной)
- `size` — размер одного элемента в байтах
- `count` — количество элементов
- `file` — указатель на файл

**Возвращает:** количество успешно прочитанных элементов

**Пример:**
```cpp
Lot lot;
fread(&lot, sizeof(Lot), 1, f);  // читаем 1 структуру размером 52 байта
// &lot — адрес куда записать
// sizeof(Lot) — размер = 52
// 1 — читаем одну штуку
// f — из этого файла
```

### fwrite(buffer, size, count, file)
Записывает данные в файл.

**Параметры:** аналогичны fread

**Пример:**
```cpp
Lot lot;
lot.id = 101;
strcpy(lot.proprietar, "Rotaru Ion");
lot.luna_nastere = 3;
lot.aria = 14.50;
fwrite(&lot, sizeof(Lot), 1, f);  // записываем структуру в файл
```

### fclose(file)
Закрывает файл и освобождает ресурсы.

**Пример:**
```cpp
fclose(f);  // всегда закрываем файл после работы
```

---

## Разбор кода по строчкам

### actual.cpp — Функция Creare()

```cpp
void Creare()
{
    FILE *f, *ft;  // объявляем 2 указателя: f — бинарный, ft — текстовый
    
    // Открываем текстовый файл для чтения
    ft = fopen("loturi.txt", "r");
    if(ft == NULL) {  // если файл не найден
        cout << "Eroare: fisierul loturi.txt nu a fost gasit!" << endl;
        getch();  // ждём нажатия клавиши
        return;   // выходим из функции
    }
    
    // Создаём бинарный файл для записи
    f = fopen("loturi.in", "wb");  // "wb" = write binary
    if(f == NULL) {
        cout << "Eroare: nu pot crea loturi.in!" << endl;
        fclose(ft);  // закрываем текстовый файл
        getch();
        return;
    }
    
    Lot lot;           // структура для хранения одной записи
    char prenume[21];  // временная переменная для имени
    
    // Читаем из текстового файла построчно
    while(fscanf(ft, "%d %s %s %d %f",
                 &lot.id,           // читаем ID
                 lot.proprietar,    // читаем фамилию
                 prenume,           // читаем имя
                 &lot.luna_nastere, // читаем месяц
                 &lot.aria) != EOF) // читаем площадь, пока не конец файла
    {
        strcat(lot.proprietar, " ");    // добавляем пробел после фамилии
        strcat(lot.proprietar, prenume); // добавляем имя
        cout << lot.proprietar << endl;  // выводим на экран
        
        // Записываем структуру в бинарный файл
        fwrite(&lot, sizeof(Lot), 1, f);
        // &lot — адрес структуры
        // sizeof(Lot) — размер = 52 байта
        // 1 — записываем одну структуру
        // f — в этот файл
    }
    
    cout << "Fisierul binar a fost creat!";
    getch();
    fclose(ft);  // закрываем текстовый файл
    fclose(f);   // закрываем бинарный файл
}
```

### actual.cpp — Функция Afisare()

```cpp
void Afisare()
{
    FILE *f;
    int n = 0;  // счётчик записей
    
    f = fopen("loturi.in", "rb");  // открываем для чтения
    if(f == NULL) {
        cout << "Eroare: fisierul loturi.in nu exista!" << endl;
        getch();
        return;
    }
    
    Lot lot;
    
    // Выводим заголовок таблицы с рамками
    printf("\n%c%-4s%c%-4s%c%-22s%c%-6s%c%-10s%c",
           186, " Nr",    // символ ║ и "Nr"
           179, " ID",    // символ │ и "ID"
           179, " Proprietar",
           179, " Luna",
           179, " Aria",
           186);          // символ ║
    
    // Читаем все записи из файла
    while(fread(&lot, sizeof(Lot), 1, f) > 0)  // пока есть данные
    {
        n++;  // увеличиваем счётчик
        
        // Выводим строку таблицы
        printf("\n%c %3d %c %3d %c %-20.20s %c %4d %c %8.2f %c",
               186, n,              // ║ номер строки
               179, lot.id,         // │ ID
               179, lot.proprietar, // │ имя (макс 20 символов)
               179, lot.luna_nastere, // │ месяц
               179, lot.aria,       // │ площадь (8 цифр, 2 после запятой)
               186);                // ║
    }
    
    printf("\n");
    getch();
    fclose(f);
}
```

### actual.cpp — Функция Modificare()

```cpp
void Modificare()
{
    FILE *f;
    f = fopen("loturi.in", "rb+");  // "rb+" = чтение и запись
    if(f == NULL) {
        cout << "Eroare: fisierul loturi.in nu exista!" << endl;
        getch();
        return;
    }
    
    Lot lot;
    int id_cautat;  // ID который ищем
    cout << "Introduceti ID-ul lotului pentru modificare: ";
    cin >> id_cautat;
    
    int gasit = 0;  // флаг: нашли или нет
    
    // Читаем файл последовательно
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.id == id_cautat) {  // нашли нужный ID
            gasit = 1;
            printf("Lot gasit: %s, aria=%.2f\n", lot.proprietar, lot.aria);
            
            cout << "Introduceti noua arie: ";
            cin >> lot.aria;  // вводим новую площадь
            
            // ВАЖНО: возвращаемся назад на одну запись
            fseek(f, -(long)sizeof(Lot), SEEK_CUR);
            // -(long)sizeof(Lot) = -52 байта
            // SEEK_CUR = от текущей позиции
            // Сейчас указатель после прочитанной записи,
            // возвращаемся в начало этой записи
            
            // Перезаписываем изменённую структуру
            fwrite(&lot, sizeof(Lot), 1, f);
            
            cout << "Modificare reusita!" << endl;
            break;  // выходим из цикла
        }
    }
    
    if(!gasit) {
        cout << "Lotul cu ID " << id_cautat << " nu a fost gasit!" << endl;
    }
    
    getch();
    fclose(f);
}
```

### service.cpp — Функция SortAria()

```cpp
void SortAria()
{
    FILE *f;
    f = fopen("loturi.in", "rb+");  // открываем для чтения и записи
    if(f == NULL) {
        cout << "Eroare: fisierul loturi.in nu exista!" << endl;
        getch();
        return;
    }
    
    Lot lot1, lot2;  // две структуры для сравнения
    int n = 0;       // количество записей
    
    // Узнаём количество записей
    fseek(f, 0, SEEK_END);           // переходим в конец
    n = ftell(f) / sizeof(Lot);      // размер_файла / 52 = количество
    
    // Bubble sort: сравниваем все пары
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            
            // Читаем i-ю запись
            fseek(f, i * sizeof(Lot), SEEK_SET);  // позиция = i * 52 от начала
            fread(&lot1, sizeof(Lot), 1, f);      // читаем в lot1
            
            // Читаем j-ю запись
            fseek(f, j * sizeof(Lot), SEEK_SET);  // позиция = j * 52 от начала
            fread(&lot2, sizeof(Lot), 1, f);      // читаем в lot2
            
            // Если первая больше второй — меняем местами
            if(lot1.aria > lot2.aria) {
                
                // Записываем lot2 на место i
                fseek(f, i * sizeof(Lot), SEEK_SET);
                fwrite(&lot2, sizeof(Lot), 1, f);
                
                // Записываем lot1 на место j
                fseek(f, j * sizeof(Lot), SEEK_SET);
                fwrite(&lot1, sizeof(Lot), 1, f);
            }
        }
    }
    
    cout << "Sortare dupa arie efectuata!" << endl;
    getch();
    fclose(f);
}
```

### service.cpp — Функция ValoareMedie()

```cpp
void ValoareMedie()
{
    FILE *f;
    f = fopen("loturi.in", "rb");  // открываем только для чтения
    if(f == NULL) {
        cout << "Eroare: fisierul loturi.in nu exista!" << endl;
        getch();
        return;
    }
    
    Lot lot;
    float suma = 0;  // сумма всех площадей
    int n = 0;       // количество записей
    
    // Читаем все записи и суммируем
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        suma += lot.aria;  // добавляем площадь к сумме
        n++;               // увеличиваем счётчик
    }
    
    if(n > 0) {
        printf("Valoarea medie a ariei: %.2f soci\n", suma / n);  // среднее
        printf("Numarul total de loturi: %d\n", n);               // количество
        printf("Suma totala a ariilor: %.2f soci\n", suma);       // сумма
    } else {
        cout << "Fisierul este gol!" << endl;
    }
    
    getch();
    fclose(f);
}
```

### service.cpp — Функция Lista1() (площадь > средней)

```cpp
void Lista1()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) {
        cout << "Eroare: fisierul loturi.in nu exista!" << endl;
        getch();
        return;
    }
    
    Lot lot;
    float suma = 0;
    int n = 0;
    
    // Первый проход: считаем среднее
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        suma += lot.aria;
        n++;
    }
    
    if(n == 0) {
        cout << "Fisier gol!" << endl;
        getch();
        fclose(f);
        return;
    }
    
    float media = suma / n;  // среднее значение
    printf("Media ariei: %.2f\nLoturi cu aria > medie:\n", media);
    
    // Возвращаемся в начало файла
    fseek(f, 0, SEEK_SET);  // 0 байт от начала = начало файла
    
    // Второй проход: выводим записи с площадью > средней
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.aria > media) {  // если больше средней
            printf("  ID=%d %-20s aria=%.2f\n",
                   lot.id, lot.proprietar, lot.aria);
        }
    }
    
    getch();
    fclose(f);
}
```

---

## Результаты тестирования

### 1. Creare — РАБОТАЕТ
Читает `loturi.txt`, создаёт бинарный `loturi.in`. Все 50 записей записываются.

### 2. Afisare — РАБОТАЕТ
Выводит таблицу с рамками: Nr, ID, Proprietar, Luna, Aria. Все 50 записей отображаются.

### 3. Adaugare — РАБОТАЕТ
Дописывает записи из `loturi.txt` в конец бинарного файла.

### 4. Modificare — РАБОТАЕТ
Ищет по ID, показывает текущие данные, позволяет изменить площадь. Тест: ID=101, aria 14.50 → 50.00 — изменилось.

### 5. SortAria — РАБОТАЕТ
Bubble sort по площади прямо в файле через fseek. После сортировки участки идут от 4.90 до 50.00.

### 6. SortNume — РАБОТАЕТ
Bubble sort по имени (strcmp). После сортировки: Ababii, Bejan, Bivol... — по алфавиту.

### 7. ValoareMedie — РАБОТАЕТ
Считает среднюю площадь, количество и сумму.

### 8. Lista1 (aria > medie) — РАБОТАЕТ
Выводит участки с площадью выше средней.

### 9. Lista2 (luna nastere) — РАБОТАЕТ
Фильтр по месяцу рождения.

### 10. Lista3 (aria maxima) — РАБОТАЕТ
Находит участок с максимальной площадью.

### 11. Lista4 (aria minima) — РАБОТАЕТ
Находит участок с минимальной площадью.

### 12. Lista5 (numar total) — РАБОТАЕТ
Общее количество и суммарная площадь.

---

## Компиляция

```bash
g++ -g -Wall -Wextra main.cpp -o lab5.exe
```

0 ошибок, 0 предупреждений.

## Как запускать

1. Открой `main.cpp` → F6
2. Пункт **1** (Creare) — создаёт бинарник из loturi.txt
3. Пункт **2** (Afisare) — проверяешь данные
4. Дальше любые пункты

## Данные (loturi.txt)

50 записей с молдавскими фамилиями из Бэлць. Формат:
```
ID Фамилия Имя МесяцРождения Площадь
101 Rotaru Ion 3 14.50
```

## Ключевые моменты

1. **Бинарный файл = массив на диске** — каждая запись занимает ровно 52 байта
2. **fseek = индексация** — `fseek(f, i * 52, SEEK_SET)` = переход к элементу i
3. **Без массивов в памяти** — все операции прямо в файле
4. **SEEK_SET, SEEK_CUR, SEEK_END** — три способа позиционирования
5. **rb+ режим** — позволяет читать и писать одновременно
