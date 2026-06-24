#pragma once

#include "Consts.h"
#include <map>
#include <string>

// ФУ словарь мнемоник и их значений для теста
class MnemoList : public FU
{
private:

    struct MkInfo
    {
        long Mk = 0;
        std::string Name;
    };

    struct FUInfo
    {
        long MkRangeBegin = 0;
        std::string Name;

        std::map<long, MkInfo> MkTable;
    };

    std::map<long, std::string> AtrTable;
    std::map<long, FUInfo> FUTable;

    LoadPoint SearchResult = {0, nullptr};

    FUInfo* CurrentFU = nullptr;

    std::string TmpString;

public:

    void AddAtr(long atr, const std::string& name)
    {
        AtrTable[atr] = name;
    }

    void AddFU(long rangeBegin, const std::string& fuName)
    {
        FUTable[rangeBegin] =
        {
            rangeBegin,
            fuName,
            {}
        };
    }

    void AddMk(long rangeBegin, long mk, const std::string& mkName)
    {
        FUTable[rangeBegin].MkTable[mk] = {mk, mkName};
    }

    virtual void ProgFU(long int MK, LoadPoint Load, FU* Sender = nullptr) override
    {
        MK %= FUMkRange;

        switch (MK)
        {
        case ListFindAndMk:
        {
            SearchResult = {0, nullptr};

            if (!Load.isIC())
                break;

            auto ic = (vector<ip>*)Load.Point;

            if (ic == nullptr || ic->empty())
                break;

            ip query = ic->front();

            if (query.atr == Atr)
            {
                long atrValue = query.Load.toInt();

                auto it = AtrTable.find(atrValue);

                if (it != AtrTable.end())
                {
                    TmpString = it->second;

                    SearchResult =
                    {
                        Cstring,
                        &TmpString
                    };
                }
            }

            else if (query.atr == FUMkBegRangeAtr)
            {
                long rangeBegin = query.Load.toInt();

                auto it = FUTable.find(rangeBegin);

                if (it != FUTable.end())
                {
                    CurrentFU = &it->second;

                    SearchResult = {TFU, CurrentFU};
                }
            }
            else if (query.atr == MkAtr)
            {
                if (CurrentFU == nullptr)
                    break;

                long mk = query.Load.toInt();
                auto it = CurrentFU->MkTable.find(mk);
                if (it != CurrentFU->MkTable.end())
                {
                    TmpString = it->second.Name;
                    SearchResult = {Cstring, &TmpString};
                }
            }

            break;
        }
        case ListFindAndLineMk:
        {
            if (!Load.isIC())
                break;

            auto ic = (vector<ip>*)Load.Point;

            if (ic == nullptr || ic->empty())
                break;

            ip query = ic->front();

            if (query.atr == MnemoAtr)
            {
                if (SearchResult.Point != nullptr) { }
                else if (CurrentFU != nullptr)
                {
                    TmpString = CurrentFU->Name;
                    SearchResult = {Cstring, &TmpString};
                }
            }
            else if (query.atr == MkListAtr)
            {
                if (CurrentFU != nullptr)
                {
                    SearchResult = {TFU, CurrentFU};
                }
            }

            break;
        }
        case ListLoadOutMk:
        {
            if (Load.Type == TLoad)
            {
                LoadPoint* out = (LoadPoint*)Load.Point;

                if (out != nullptr)
                    *out = SearchResult;
            }

            break;
        }
        case ListSubDownMk:
        {
            break;
        }
        case ListSubUpMk:
        {
            CurrentFU = nullptr;
            break;
        }

        default:
            CommonMk(MK, Load, Sender);
            break;
        }
    }
};

//Sep * -4
const int Var = -14;
//MkExec * -304 // ĚĘ äë˙ ďîńëĺäóţůĺăî âűďîëíĺíč˙
//MkExtend * -25 // Đŕńřčđĺííŕ˙ ĚĘ
const int End = -27;
const int IC = -44;
//FUTemplate * -303 \\ Ńńűëęŕ íŕ ýňŕëîííîĺ ÔÓ äë˙ ńîçäŕíč˙ íîâîăî ÔÓ
//FU
//IC * IcPointer
//IP * -330
//ProgAtr * -331

MnemoList CreateMnemoList()
{
    MnemoList list;

    // ============================================================
    // Атрибуты
    // ============================================================

    list.AddAtr(-2,  "Mnemo");
    list.AddAtr(-8,  "Atr");
    list.AddAtr(End, "End");

    list.AddAtr(-80, "ListLine");
    list.AddAtr(-6,  "Obj");

    list.AddAtr(ListSub, "ListSub");

    list.AddAtr(MkAtr,     "Mk");
    list.AddAtr(Var,    "Var");
    list.AddAtr(IC,     "IC");

    list.AddAtr(FUAtr,
                "FUType");


    return list;
}