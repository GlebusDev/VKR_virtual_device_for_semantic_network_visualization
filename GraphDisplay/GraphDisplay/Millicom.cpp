#include <FL/Fl.H>
#include <FL/Fl_Window.H>

#include "Consts.h"
#include <iostream>
#include <string>
#include <fstream>
#include "ALU.h"
#include <thread>
#include "GraphDisplay.h"


using namespace std;

IC_type generateBigGraph(int depth = 20, int width = 5)
{
	vector<IC_type> nodes;
	nodes.reserve(depth);

	for (int i = 0; i < depth; ++i)
	{
		IC_type node = new vector<ip>();
		nodes.push_back(node);
	}

	for (int i = 0; i < depth; ++i)
	{
		auto node = nodes[i];

		for (int j = 0; j < width; ++j)
		{
			ip v;
			v.atr = j;
			v.Load.Ind = j;
			v.Load.Type = Tstring;

			string* val = new string(
				"node_" + to_string(i) + "_" + to_string(j)
			);

			v.Load.Point = val;

			node->push_back(v);
		}

		if (i + 1 < depth)
		{
			ip forward;
			forward.atr = 1000 + i;
			forward.Load.Ind = 999;
			forward.Load.Type = TIC;
			forward.Load.Point = nodes[i + 1];

			node->push_back(forward);
		}

		if (i > 0)
		{
			ip back;
			back.atr = 2000 + i;
			back.Load.Ind = 998;
			back.Load.Type = TIC;
			back.Load.Point = nodes[i - 1];

			node->push_back(back);
		}

		if (i % 3 == 0)
		{
			ip self;
			self.atr = 3000 + i;
			self.Load.Ind = 997;
			self.Load.Type = TIC;
			self.Load.Point = node;

			node->push_back(self);
		}
	}

	return nodes[0];
}

// библиотека FLTK требует наличия хотя бы одного окна для запуска цикла обработки событий
void FuWorker(int argc, char* argv[], Fl_Window* hideWindow)
{
	IC_type node1, node2, node3, node4;
	node1 = new vector<ip>;
	node2 = new vector<ip>;
	node3 = new vector<ip>;
	node4 = new vector<ip>;

	ip ip1_1;
	ip1_1.atr = 1;
	ip1_1.Load.Ind = 0;
	ip1_1.Load.Type = Tint;
	int ip1_1_value = 555;
	ip1_1.Load.Point = &ip1_1_value;

	ip ip1_2;
	ip1_2.atr = 2;
	ip1_2.Load.Ind = 1;
	ip1_2.Load.Type = Cstring;
	string ip1_2_value = "some string";
	ip1_2.Load.Point = &ip1_2_value;

	ip ip1_3;
	ip1_3.atr = 3;
	ip1_3.Load.Ind = 2;
	ip1_3.Load.Type = TIC;
	ip1_3.Load.Point = node2;

	node1->push_back(ip1_1);
	node1->push_back(ip1_2);
	node1->push_back(ip1_3);

	ip ip2_1;
	ip2_1.atr = 10;
	ip2_1.Load.Ind = 0;
	ip2_1.Load.Type = Tstring;
	string ip2_1_value = "string2";
	ip2_1.Load.Point = &ip2_1_value;

	ip ip2_2;
	ip2_2.atr = 11;
	ip2_2.Load.Ind = 1;
	ip2_2.Load.Type = TIC;
	ip2_2.Load.Point = node3;

	node2->push_back(ip2_1);
	node2->push_back(ip2_2);

	ip ip3_1;
	ip3_1.atr = 1;
	ip3_1.Load.Ind = 0;
	ip3_1.Load.Type = Tint;
	int ip3_1_value = 9;
	ip3_1.Load.Point = &ip3_1_value;

	ip ip3_2;
	ip3_2.atr = 2;
	ip3_2.Load.Ind = 1;
	ip3_2.Load.Type = TLoadArray;
	vector<LoadPoint> ip3_2_value;
	ip3_2.Load.Point = &ip3_2_value;

	node3->push_back(ip3_1);
	node3->push_back(ip3_2);

	ip ip4_1;
	ip4_1.atr = 1;
	ip4_1.Load.Ind = 0;
	ip4_1.Load.Type = Tint;
	int ip4_1_value = 111;
	ip4_1.Load.Point = &ip4_1_value;

	ip ip4_2;
	ip4_2.atr = 2;
	ip4_2.Load.Ind = 1;
	ip4_2.Load.Type = TIC;
	ip4_2.Load.Point = node2;

	node4->push_back(ip4_1);
	node4->push_back(ip4_2);

	LoadPoint element1, element2;

	element1.Type = TIC;
	element1.Point = node4;

	string str2 = "hello";
	element2.Type = Cstring;
	element2.Point = &str2;

	ip3_2_value.push_back(element1);
	ip3_2_value.push_back(element2);

	auto bigGraphNode = generateBigGraph();

	LoadPoint graphLoadPoint;
	graphLoadPoint.Ind = 0;
	graphLoadPoint.Type = TIC;
	graphLoadPoint.Point = bigGraphNode;
	// graphLoadPoint.Point = node1;

	GraphDisplay gd(nullptr, nullptr);

	gd.ProgFU(1, graphLoadPoint);

	delete hideWindow; // удаляем скрытое окно и цикл обработки событий завершается
}

int main(int argc, char* argv[])
{
	system("chcp 1251");

	Fl::lock(); // нужно для синхронизации доступа к ui ресурсам fltk

	// невидимое окно якорь, чтобы Fl::run работал
	auto anchor = new Fl_Window(1, 1);
	anchor->border(0);
	anchor->position(-1000, -1000);
	anchor->show();

	thread workerThread(FuWorker, argc, argv, anchor);

	Fl::run();

	workerThread.join();

	system("pause");
	return 0;
}