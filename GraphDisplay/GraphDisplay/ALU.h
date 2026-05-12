#pragma once
#include "Consts.h"
#include <functional>

//bool comp(LoadPoint x, LoadPoint y);
// РљРѕРЅС‚РµРєСЃС‚ РђР›РЈ
class MkAdr {
public:
	int Mk = -1;
	LoadPoint Adr = {0, nullptr};
};

class ALUContext
{
public:
	vector<LoadPoint>* accumVect; // Р’РµРєС‚РѕСЂРЅС‹Р№ Р°РєРєСѓРјСѓР»СЏС‚РѕСЂ
	unsigned int accumType = 0; // РўРёРї РґР°РЅРЅС‹С…
	double		accum = 0;		// РЎРєР°Р»СЏСЂРЅС‹Р№ Р°РєРєСѓРјСѓР»СЏС‚РѕСЂ
	string		accumStr;		// СЃС‚СЂРѕРєРѕРІРѕР№ Р°РєРєСѓР»СЏС‚РѕСЂ
	long int Ind = 0; // РРЅРґРµРєСЃ СЌР»РµРјРµРЅС‚Р° РІРµРєС‚РѕСЂР°
	bool IndF = false; // С„Р»Р°Рі СѓСЃС‚Р°РЅРѕРІРєРё РёРЅРґРµРєСЃР°
	long int IndAutoInc = 0; // Р’РµР»РёС‡РёРЅР° Р°РІС‚РѕРёРЅРєСЂРµРјРµРЅС‚Р°С†РёРё РёРЅРґРµРєСЃР° РІРµРєС‚РѕСЂР°
	void* ConfineStart = nullptr, * ConfineExpression = nullptr, * ConfineBorder = nullptr, * ConfineInc = nullptr; // РљРѕРЅС„Р°Р№РЅ
	// TLoadArray - С‚РёРї РЅР°РіСЂСѓР·РєР°, РѕР±РѕР·РЅР°С‡Р°СЋС‰РёР№ РІРµРєС‚РѕСЂ РЅР°РіСЂСѓР·РѕРє
		vector<LoadPoint>* accumPoint = nullptr;	// РЈРєР°Р·Р°С‚РµР»СЊ РЅР° Р°РєРєСѓРјСѓР»СЏС‚РѕСЂ (РІРµРєС‚РѕСЂ, РјР°С‚СЂРёС†Р° Рё С‚.Рї.)
//	vector<int> MkOut; // РІРµРєС‚РѕСЂ РњРљ РґР»СЏ  СЂРµР·СѓР»СЊР°С‚РѕРІ
//	vector<LoadPoint> OutAdr; // РІРµРєС‚РѕСЂ Р°РґСЂРµСЃРѕРІ РґР»СЏ Р·Р°РїРёСЃРё СЂРµР·СѓР»СЊС‚Р°С‚РѕРІ
	vector <MkAdr> OutMkAdr; // Р‘СѓС„РµСЂ РґР»СЏ СѓРєР°Р·Р°РЅРёСЏ РїРѕСЂСЏРґРєР° СЃР»РµРґРѕРІР°РЅРёСЏ РІС‹РґР°С‡Рё РІРµРєС‚РѕСЂРЅС‹С… СЂРµР·СѓР»СЊС‚Р°С‚РѕРІ РІС‹С‡РёСЃР»РµРЅРёСЏ

	bool VectOut = false; // Р’РµРєС‚РѕСЂРЅР°СЏ РІС‹РґР°С‡Р° СЂРµР·СѓР»СЊС‚Р°С‚Р°
};

class ALU : FU
{
//	bool comp(LoadPoint x, LoadPoint y); // РџРѕРґРїСЂРѕРіСЂР°РјРјР° РґР»СЏ СЃСЂР°РІРЅРµРЅРёСЏ СЌР»РµРјРµРЅС‚РѕРІ РІРµРєС‚РѕСЂР°
//	void ProgExec(void* Uk, unsigned int CycleMode = 0, FU* Bus = nullptr, vector<ip>::iterator* Start = nullptr) override; // РСЃРїРѕР»РЅРµРЅРёРµ РїСЂРѕРіСЂР°РјРјС‹ РёР· РРљ
//	void ProgExec(LoadPoint Uk, unsigned int CycleMode = 0, FU* Bus = nullptr, vector<ip>::iterator* Start = nullptr) override; // РСЃРїРѕР»РЅРµРЅРёРµ РїСЂРѕРіСЂР°РјРјС‹ РёР· РРљ

//	vector<int> ExecCounter; // Стек счетчиков повторений подпрограммы в ИК
//	long int ExecRepeat = 1; // Текущее количество повторений подпрограммы

public:
	unsigned int accumType = 0; // РўРёРї РґР°РЅРЅС‹С…
	double		accum = 0;		// РЎРєР°Р»СЏСЂРЅС‹Р№ РІС‹С…РѕРґРЅРѕР№ Р°РєРєСѓРјСѓР»СЏС‚РѕСЂ (РёР· РЅРµРіРѕ РґСЂСѓРіРёРµ Р¤РЈ РјРѕРіСѓС‚ СЃС‡РёС‚Р°С‚СЊ Р·РЅР°С‡РµРЅРёРµ Р°РєРєСѓРјСѓР»СЏС‚РѕСЂР° РїРѕ СЃСЃС‹Р»РєРµ)
	string		accumStr;		// СЃС‚СЂРѕРєРѕРІРѕР№ Р°РєРєСѓР»СЏС‚РѕСЂ
	void* accumVect = nullptr;	// РЈРєР°Р·Р°С‚РµР»СЊ РЅР° Р°РєРєСѓРјСѓР»СЏС‚РѕСЂ (РІРµРєС‚РѕСЂ, РјР°С‚СЂРёС†Р° Рё С‚.Рї.)
	long int Ind = -1; // РРЅРґРµРєСЃ РІРµРєС‚РѕСЂР° РёР»Рё РРљ

	vector<ALUContext> Stack = {}; // РЎС‚РµРє Р°РєРєСѓРјСѓР»СЏС‚РѕСЂРѕРІ
	vector<long int> Anses = {}; // РЎС‚РµРє ans (С…СЂР°РЅСЏС‚СЃСЏ РёРЅРґРµРєСЃС‹ СѓСЂРѕРІРЅРµР№ Р°РєРєСѓРјСѓР»СЏС‚РѕСЂР°, РєРѕС‚РѕСЂС‹Рµ СЏРІР»СЏСЋС‚СЃ ans-Р°РјРё
	vector<LoadVect_type> VectStore = {}; // Р’РµРєС‚РѕСЂ РІСЂРµРјРµРЅРЅС‹С… РІРµРєС‚РѕСЂРЅС‹С… Р°РєРєСѓРјСѓР»СЏС‚РѕСЂРѕРІ

	ALU(FU* parent, FU* Templ = nullptr) { Bus = (FU*)parent; Parent = parent; FUtype = 17; ProgFU(0, { 0, nullptr });
	Alu = (FU*)this; // РќР°СЃС‚СЂРѕРёС‚СЊ СЃСЃС‹Р»РєСѓ РЅР° РђР›РЈ РЅР° СЃР°РјРѕРіРѕ СЃРµР±СЏ
	ALUCreating = false;
	};
	void ProgFU(long int MK, LoadPoint Load, FU* Sender = nullptr) override;
	FU* Receiver = nullptr; // РџСЂРёРµРјС‰РёРє РґР°РЅРЅС‹С…
	FU* Copy() override; // РџСЂРѕРіСЂР°РјРјР° РєРѕРїРёСЂРѕРІР°РЅРёСЏ Р¤РЈ
	FU* TypeCopy() override; // РЎРѕР·РґР°С‚СЊ Р¤РЈ С‚Р°РєРѕРіРѕ Р¶Рµ С‚РёРїР° (РЅРµ РєРѕРїРёСЂСѓСЏ РєРѕРЅС‚РµРєСЃС‚
	void VectOperation(long int MK, LoadPoint Load); // Р РµР°Р»РёР·Р°С†Р°СЏ РІРµРєС‚РѕСЂРЅС‹С… РѕРїРµСЂР°С†РёР№
	void		add(LoadPoint load);
	void		Clear();
	void* VarNew(LoadPoint load); // New value of accum
	long int   MKExt=-1, MkOutExt; // Р’РЅРµС€РЅСЏСЏ РњРљ РґР»СЏ РІС‹РїРѕР»РЅРµРЅРёСЏ
	void* ErrProg = nullptr; // РџСЂРѕРіСЂР°РјРјР° РѕС€РёР±РєРё РІС‹С‡РёСЃР»РµРЅРёР№
	void* VectErrProg = nullptr; // РџСЂРѕРіСЂР°РјРјР° РѕС€РёР±РєРё РІРµРєС‚РѕСЂРЅРѕР№ РѕРїРµСЂР°С†РёРё
	void* OutOfRangeErrProg = nullptr; // РџСЂРѕРіСЂР°РјРјР° РѕС€РёР±РєРё Р’С‹С…РѕРґ РёРЅРґРµРєСЃР° Р·Р° РїСЂРµРґРµР»С‹ СЂР°Р·СЂРµС€РµРЅРЅРѕРіРѕ РґРёР°РїР°Р·РѕРЅР°
	void* TypeMismatchErrProg = nullptr; // РџСЂРѕРіСЂР°РјРјР° РѕС€РёР±РєРё РЅРµСЃРѕРѕС‚РІРµС‚СЃС‚РІРёСЏ С‚РёРїРѕРІ
	void* DivByZeroErrProg = nullptr; // РџСЂРѕРіСЂР°РјРјР° РѕС€РёР±РєРё РґРµР»РµРЅРёСЏ РЅР° РЅСѓР»СЊ
	void		set(LoadPoint load);
	void		error_msg(int error_code);
	void		calc(int MK, LoadPoint load);
	void		sub(LoadPoint load);
	void		div(LoadPoint load);
	void		div_int(LoadPoint load);
	void		mult(LoadPoint load);
	void		inc(LoadPoint load);
	void		dec(LoadPoint load);
	LoadPoint	get();
	bool		getLogic();
	bool		getSign(); // 0 - РїРѕР»РѕР¶РёС‚РµР»СЊРЅРѕРµ С‡РёСЃР»Рѕ, 1 - РѕС‚СЂРёС†Р°С‚РµР»СЊРЅРѕРµ
	bool		getLogic(LoadPoint load);
	void		Out(LoadPoint); // пїЅпїЅпїЅпїЅпїЅпїЅ пїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅ пїЅ пїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅпїЅ
	void		fu_min(LoadPoint load);
	void		fu_max(LoadPoint load);
	void		fu_cos(LoadPoint Load);
	void		fu_sin(LoadPoint Load);
	void		fu_tan(LoadPoint Load);
	void		fu_asin(LoadPoint Load);
	void		fu_acos(LoadPoint Load);
	void		fu_atan(LoadPoint Load);
	void		fu_mod(LoadPoint load);
	void		fu_sqrt(LoadPoint Load);
	void		fu_pow(LoadPoint load);
	void		fu_abs(LoadPoint Load);
	void		fu_ceil(LoadPoint Load);
	void		fu_floor(LoadPoint Load);
	void		fu_round(LoadPoint Load);
	void		fu_log(LoadPoint Load);
	void		fu_log10(LoadPoint Load);
	void		fu_log2(LoadPoint Load);
	void		fu_exp(LoadPoint Load);
	void		fu_random(LoadPoint Load);
	void		fu_inverse(LoadPoint load);
	void		fu_and(LoadPoint load);
	void		fu_or(LoadPoint load);
	void		fu_xor(LoadPoint load);
	void		fu_or_bit(LoadPoint load);
	void		fu_and_bit(LoadPoint load);
	void		fu_mr_bit(LoadPoint load);
	void		fu_ml_bit(LoadPoint load);
	void		fu_inv_bit(LoadPoint load);
	void		EQ(LoadPoint load);
	void		NotEQ(LoadPoint load);
	void		Bigger(LoadPoint load);
	void		BiggerEQ(LoadPoint load);
	void		Smaller(LoadPoint load);
	void		SmallerEQ(LoadPoint load);
	void		Remainder(LoadPoint load);
	void		XOR_BIT(LoadPoint load);
	void		Compar3Way(LoadPoint load);// РўСЂРµС…СЃС‚РѕСЂРѕРЅРЅРµРµ СЃСЂР°РІРЅРµРЅРёРµ
	void	getCos(LoadPoint Load);
	void	getSin(LoadPoint Load);
	// Р’РµРєС‚РѕСЂРЅС‹Рµ РѕРїРµСЂР°С†РёРё
	void	append(LoadPoint Load);
	void		emptyvect(long size); // РЎРѕР·РґР°С‚СЊ РїСѓСЃС‚РѕР№ РІРµРєС‚РѕСЂ
	void		concat(LoadPoint Load); // РљРѕРЅРєР°С‚РµРЅР°С†РёСЏ РІРµРєС‚РѕСЂРѕРІ
	void        vecmult(LoadPoint Load);// СѓРјРЅРѕР¶РµРЅРёРµ РІРµРєС‚РѕСЂРѕРІ
	void length(LoadPoint Load);
	void clear(LoadPoint Load);
	void push_back(LoadPoint Load);
	void emplace_back(LoadPoint Load);
	void pop_back(LoadPoint Load);
	void insert(LoadPoint Load);
	void emplace(LoadPoint Load);
	void pop_backMk(LoadPoint Load);
	void Sort(LoadPoint Load, bool revers=false); // РЎРѕСЂС‚РёСЂРѕРІРєР° Revers - С„Р»Р°Рі РѕР±СЂР°С‚РЅРѕР№ СЃРѕСЂС‚РёСЂРѕРІРєРё
	void Reverse(LoadPoint Load);
	void lenMk(LoadPoint Load);
	void pop(LoadPoint Load);
	void del(LoadPoint Load);
	// РџРѕРґСЂРѕРіСЂР°РјРјС‹ СЃРѕРѕР±С‰РµРЅРёР№ РѕР± РѕС€РёР±РєР°С…

};