/* третий вариант программы работы с однонаправленым связным списком
Суть изменений в возможности  добавлять и удалять элементы списка.
В программе реализованно меню чтобы пользователь мог интеркативно
работать с программой*/

/*
выполнил Вяльмисов Даниил
Code::Blocks v.16.01
GNU GCC compiler (-std=c99)
v.p.2.0
VMware Fusion(Windows 11 64-bit) on Mac M3Pro 18gb
25/10/2025
*/

#include <stdio.h>
#include <stdlib.h>// для malloc() и exit()
#include <ctype.h>
#include <conio.h>//  для getch()
#include <windows.h>

// шаблон узла
struct cpu
{
    char model[15];
    char freq[11];
    struct cpu * next; // указатель на следующий элемент
};

// указатели для работы со списком
struct cpu * first;
struct cpu * newNode; // new не рекомендуется использовать(ф-ция в С++)
struct cpu * current; // через него мы будем работать

// прототипы ф-ций
struct cpu * makeNode(void); // выделяем память под узел
void addNode(void); // добавляем узел в список
void deleteNode(void); // удаляем узел из списка
void showList(void);// вывод на экран всего списка
int menu(void); //  меню выбора действий программы



int main()
{
    system("chcp 1251>NULL");

    int choice = 0;
    first = NULL;// при запуске программы списка по факту еще нет
                 //и это надо явно обозначить

    while(1)
    {
        choice = menu(); // пользователь делает выбор пункта меню
        switch(choice)
        {
        case 'S':
            showList();
            break;
        case 'A':
            addNode();
            break;
        case 'D':
            deleteNode();
            break;
        case 'Q':
            puts("Всего хорошегоооо!");
            exit(EXIT_SUCCESS);
            break;
        default:
            puts("Некорректный ввод.");
            break;
        }
    }
    return 0;
}

// создаем элемент списка
struct cpu * makeNode(void)
{
    struct cpu * tempCpu;
    tempCpu = (struct cpu *) malloc(sizeof(struct cpu));
    if(tempCpu==NULL)
    {
        puts("Невозможно выделить память под новый элемент списка!\n");
        system("pause");
        exit(1);
    }
    return tempCpu;
}

// выводит варианты действий пользователя
int menu(void)
{
    int ch = 0;
    printf("S - показать список, А - добавить элемент, \
D - удалить элемент, Q - выход\n");
    ch = getch();
    putchar(ch); putch('\n');
    ch = toupper(ch); // чтобы ввод работал для разных регистров букв
    return ch;
}

// выводим данные на экран
void addNode(void)
{
    if (first==NULL)// сперва проверка есть ли хоть один элемент
    {
        first = makeNode(); // создать первый элемент
        current = first;// сделать его текущим
    }
    else // если в списке уже есть элементы
    {
        current = first;// сделать первый текущим
        while (current->next != NULL)// ищем последний элемент списка
            current = current->next; // и делаем его текущим
        newNode = makeNode(); // создали новый элемент
        current->next = newNode; // поставили его в конец списка
        current = newNode;// сделал его текущим
    }
    printf("Введите название модели процессора (не более 14 символов): ");
    fgets(current->model, 15, stdin);
    printf("Введите тактовую частоту процессора в Гц (не более 10 символов): ");
    fgets(current->freq, 11, stdin);
    current->next = NULL;// нужно не забыть, указать адрес следующего
                         // не существующего элемента(закрыть список)
}

// выводим на экран весь список
void showList(void)
{
    int count = 1; // номер выводимого элемента

    if (first==NULL)// если список пустой
    {
        printf("Список пуст! Сперва добавьте в него элементы. \n");
        return;
    }
    puts("Список:");
    current = first; // начинаем обход списка с первого элемента
    while (current != NULL)// пока элементы существуют
    {
        printf("Запись №%d: %s %s\n", count, current->model, current->freq);
        current = current->next; // делаем следующий узел текущим
        count++;
    }
}
// удаляем узел из списка
void deleteNode(void)
{
    struct cpu * previous; // адрес предшествующего элемента удаляемому
    unsigned delNum; // номер удаляемого элемента
    unsigned num = 1; // текущий по порядку элемент

    if (first == NULL)// проверка есть ли хотя бы 1 элемент
    {
        puts("Список пустой - удалять нечего!");
        return;
    }
    puts("Пожалуйста, выберите узел для удаления:");
    showList(); // выводим список
    printf("Удалить узел: ");
    scanf("%u", &delNum);
    fflush(stdin);
    current = first; // делаем первый узел текущим
    previous = NULL; // у перового элемента нет предыдущего
    while(num != delNum)// в цикле проверим есть ли такой элемент
    {
        previous = current; // сохраняем текущее значение
        current = current->next; // обходим список по порядку
        num++;
        if (current==NULL)// достигли конца списка
        {
            puts("Такой записи в списке нет.");
            return;
        }
    }
    if (previous == NULL)// если удаляем первый элемент
        first = current->next; // сделать первым следующий элемент
    else // пердыдущая запись должна указывать на следующую, как бы перескакивая текущую
        previous->next = current->next;

    printf("Запись №%u удалена\n", delNum);
    free(current); // высвобождает память от удаленного узла
    return;
}
