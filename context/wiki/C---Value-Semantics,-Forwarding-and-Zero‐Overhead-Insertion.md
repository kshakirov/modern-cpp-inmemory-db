# C++ Value Semantics, Forwarding and Zero-Overhead Insertion

## Зачем эта заметка

При реализации вставки строки в `Table` появилась конструкция:

```cpp
template<typename... Args>
void insert_row(Args&&... args) {
    std::apply([&](auto&... cols) {
        ((cols.insert(std::forward<Args>(args))), ...);
    }, columns);
}
```

На первый взгляд это выглядит как набор независимых трюков C++.

На самом деле здесь встречаются три разных механизма:

1. parameter packs и fold expressions;
2. распаковка `std::tuple` через `std::apply`;
3. value semantics C++, rvalue references и perfect forwarding.

Цель заметки — зафиксировать не только **как** работает код, но и **зачем** эти механизмы вообще нужны нашей in-memory DB.

---

## 1. Два пакета

Для таблицы:

```cpp
Table<
    Column<"name", std::string>,
    Column<"id", int>
> table;
```

существует compile-time пакет типов:

```text
Cols... =
    Column<"name", std::string>,
    Column<"id", int>
```

При вызове:

```cpp
table.insert_row("Kirill", 42);
```

возникает второй пакет:

```text
Args... =
    тип первого аргумента,
    тип второго аргумента
```

Концептуальная задача вставки очень проста:

```text
column[0] ← arg[0]
column[1] ← arg[1]
...
```

То есть две структуры сопоставляются **позиционно**.

---

## 2. Зачем нужен `std::apply`

Физически колонки хранятся в:

```cpp
std::tuple<Cols...> columns;
```

`std::apply` не вызывает функцию отдельно для каждого элемента tuple.

Вместо этого:

```cpp
std::apply(f, columns);
```

концептуально превращает:

```text
tuple(col1, col2, col3)
```

в один вызов:

```cpp
f(col1, col2, col3);
```

Поэтому:

```cpp
[&](auto&... cols)
```

получает элементы tuple как пакет параметров:

```text
cols... = col1, col2, col3
```

`cols` не является полем `Table`.

Это локальное имя пакета параметров самой lambda-функции.

---

## 3. Почему `auto&... cols`

Колонки нельзя получать по значению:

```cpp
auto... cols
```

поскольку тогда lambda работала бы с копиями объектов `Column`.

Нам нужны реальные колонки внутри:

```cpp
table.columns
```

поэтому используются ссылки:

```cpp
auto&... cols
```

Концептуально:

```text
table.columns
     │
     ├── Column 0 ← col0&
     ├── Column 1 ← col1&
     └── Column 2 ← col2&
```

Изменение `col0` означает изменение настоящей колонки таблицы.

---

## 4. Fold expression

Скелет операции можно увидеть, временно убрав `std::forward`:

```cpp
((cols.insert(args)), ...);
```

Здесь одновременно раскрываются два parameter pack:

```text
cols...
args...
```

Раскрытие происходит позиционно:

```text
col0 ↔ arg0
col1 ↔ arg1
col2 ↔ arg2
```

Концептуальный результат:

```cpp
col0.insert(arg0);
col1.insert(arg1);
col2.insert(arg2);
```

Это compile-time аналог нашей простой мысленной модели:

```text
for each column/value pair:
    insert value into column
```

Но обычный runtime `for` не может перебирать различные типы колонок.

Pack expansion генерирует необходимые конкретные выражения во время компиляции.

---

## 5. Почему вообще существуют lvalue и rvalue

Исторические названия `lvalue` и `rvalue` могут создавать ложное впечатление, что речь просто идёт о левой и правой стороне присваивания.

Для современного C++ важнее другое.

C++ имеет сильную **value semantics**.

Например:

```cpp
std::vector<int> a(1'000'000);
std::vector<int> b = a;
```

`a` и `b` — два самостоятельных объекта.

Это не две ссылки на один объект.

Поэтому создание `b` из `a` может означать реальное копирование миллиона элементов.

Но если исходный объект больше не нужен:

```cpp
std::vector<int> b = std::move(a);
```

его ресурс можно передать новому объекту.

Вместо:

```text
a → buffer A

COPY

b → buffer B
```

может произойти примерно:

```text
a → relinquished state
b → original buffer
```

Следовательно, различие категорий значений связано не просто с синтаксисом выражений.

Оно позволяет C++ выразить важное свойство:

```text
источник необходимо сохранить
```

или:

```text
ресурс источника разрешено передать
```

---

## 6. Rvalue reference

Запись:

```cpp
T&&
```

обозначает rvalue reference.

Например:

```cpp
void f(std::string&& value);

f(std::string{"Kirill"});
```

`value` является ссылкой на временный объект.

Новый `std::string` только ради параметра функции создавать не требуется:

```text
temporary std::string
        ↑
        │
      value
```

Важно:

> rvalue reference — это всё ещё ссылка.

Она сама ничего не перемещает.

---

## 7. Forwarding reference

В шаблонном контексте:

```cpp
template<typename T>
void f(T&& value);
```

`T&&` имеет особое поведение и называется forwarding reference.

Она может принять как lvalue:

```cpp
std::string s;
f(s);
```

так и rvalue:

```cpp
f(std::string{"Kirill"});
```

Для lvalue:

```text
T = std::string&
```

и после reference collapsing:

```text
T&&
=
std::string& &&
=
std::string&
```

Для rvalue:

```text
T = std::string
```

следовательно:

```text
T&&
=
std::string&&
```

Таким образом deduction сохраняет информацию о том, каким образом аргумент пришёл в функцию.

---

## 8. Зачем нужен `std::forward`

После входа в функцию параметр имеет имя:

```cpp
value
```

А именованное выражение само является lvalue-выражением.

Поэтому простая передача:

```cpp
next(value);
```

теряет информацию о том, был исходный аргумент lvalue или rvalue.

`std::forward<T>(value)` восстанавливает исходную категорию:

```text
исходный lvalue
      ↓
std::forward
      ↓
lvalue

исходный rvalue
      ↓
std::forward
      ↓
rvalue
```

Поэтому perfect forwarding можно понимать как правило:

> промежуточная абстракция не должна менять способ передачи значения без необходимости.

---

## 9. Что происходит сейчас в `insert_row`

Наш код:

```cpp
template<typename... Args>
void insert_row(Args&&... args) {
    std::apply([&](auto&... cols) {
        ((cols.insert(std::forward<Args>(args))), ...);
    }, columns);
}
```

можно читать следующим образом:

```text
Args&&... args
    │
    │ принять значения и сохранить
    │ информацию об их value category
    ▼

std::apply(..., columns)
    │
    │ распаковать tuple
    ▼

auto&... cols
    │
    │ ссылки на настоящие Column
    ▼

fold expression
    │
    │ col0 ↔ arg0
    │ col1 ↔ arg1
    │ ...
    ▼

Column::insert(...)
```

---

## 10. Проблема текущего `Column::insert`

Сейчас:

```cpp
int insert(T val) {
    column.push_back(val);
    return 1;
}
```

Здесь perfect forwarding заканчивается.

Даже если сверху пришёл временный объект:

```cpp
table.insert_row(std::string{"Kirill"}, 42);
```

цепочка примерно выглядит так:

```text
temporary std::string
        ↓
      rvalue
        ↓
std::forward
        ↓
      rvalue
        ↓
Column::insert(T val)
        ↓
создан локальный val
        ↓
val является lvalue
        ↓
column.push_back(val)
        ↓
COPY
```

Следовательно, верхний уровень пытается сохранить value category, но нижний уровень не проводит эту информацию до физического storage.

---

## 11. Zero-overhead критерий для вставки

Наша цель — не «использовать `std::forward` везде».

Наша цель:

> не выполнять работу, которой не требует семантика операции.

Для существующего объекта:

```cpp
std::string name = "Kirill";
table.insert_row(name, 42);
```

таблица должна получить собственное значение.

Следовательно, в storage в конечном итоге требуется копирование:

```text
name
  │
  │ COPY
  ▼
column storage
```

Но промежуточные копии нам не нужны.

Для временного объекта:

```cpp
table.insert_row(std::string{"Kirill"}, 42);
```

его ресурс можно передать непосредственно storage:

```text
temporary
    │
    │ MOVE
    ▼
column storage
```

Поэтому желаемая физическая семантика:

```text
lvalue
   ↓
одна необходимая COPY
   ↓
storage


rvalue
   ↓
MOVE
   ↓
storage
```

Без промежуточных копирований.

---

## 12. Главный вывод

`std::apply`, fold expressions и `std::forward` сами по себе не являются целью проекта.

Они нужны только тогда, когда позволяют выразить нашу модель без дополнительного runtime-механизма и без лишней физической работы.

Для нашей DB цепочка требований выглядит так:

```text
strong value semantics
        ↓
typed columns
        ↓
heterogeneous tuple storage
        ↓
compile-time positional expansion
        ↓
preservation of value category
        ↓
copy only when semantically necessary
        ↓
move when ownership may be transferred
        ↓
zero unnecessary overhead
```

Поэтому принцип для дальнейшей реализации:

> **Zero-overhead insertion означает не отсутствие копирования вообще, а отсутствие лишнего копирования.**

Если таблице передан lvalue, она должна получить собственное значение без промежуточных копий.

Если таблице передан rvalue, его ресурсы должны иметь возможность пройти до физического storage через move semantics.

Следующий эксперимент должен определить минимальный интерфейс `Column::insert`, который реализует именно этот контракт и не добавляет механизмов сверх необходимого.
