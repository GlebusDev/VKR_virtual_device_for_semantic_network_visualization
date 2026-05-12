// Таблица соотвествия адресов
#pragma once
#include "Consts.h"
class LocatTable
{
private:
	vector<vector<void*>>* Table; // Таблица соответствия адресов
	long int ind = -1; // Индекс адреса в таблице адресов (при -1 используется вектора индексов)
	vector<int> indVect; // Индекс адреса в таблице адресов
	void *HostPoint = nullptr; // Буфер для указателя
public:
	LocatTable(); // конструктор класса, вызывается при создании объекта таблицы
	void HostPointSet(void* Point) { HostPoint=Point;}; // Установить значение в буфер для указателя
	void* EqLoacat(void* Point, int index=-1); // Возвращает адрес, соответствующий запрошенномую, index - индекс указателя в строке, при index<0 используется поле класса ind
	long int Index(void* Point); // Возвращается индекс найденного указателя (если указатель не найден, возвращается -1)
	void AddLine(void* Point); // Добавляет новую линию в таблицу соответствия адресов и записывает в нее адрес
	void AddToLastLine(void* Point); // Добавляет адрес в последнюю линию таблицы соотвитствия адресов
	bool AddPoint(void* Point, void* HostPoint); // Ищется линия с адресом HostPoint и в нее добавляется адрес Point
	void AddPointToHost(void* Point) { AddPoint(Point, HostPoint); }; // Ищется линия с адресом HostPoint (поле класса) и в нее добавляется адрес Point
	void Clear(); // Сброс указателя таблицы соотвествия адресов
	void TableClear(); // Очистка таблицы соотвествия адресов
	vector<void*>* GetRow(void* Point);
	vector<void*>* GetLine(void* Point); // Выдать ссылку на линию списка, где обнаружилось совпадение
	bool Empty(); // Проверка на пустоту таблицы
	long int LineCount(); // Возвращает количество линий в таблице
	void DelLastLine(long int Count=1); // Удаляет Count последних строк таблицы 
	bool DelLineWithPoint(void* Point); // Удаление строки, в которой записан адрес Point, возвращает true, если удаление состоялось
	bool DelCopy(void* Point); //удаление копии (столбца строки, в котором записан адрес копии)
};