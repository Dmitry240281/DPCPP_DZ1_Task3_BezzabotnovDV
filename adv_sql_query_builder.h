#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

struct SqlSelectQuery
{
    string name;
    vector<string> column;
    string bd;
    //map<string, string> where;
    map<map<string, string>, string> where_sing;
    string sign;
};

class SqlSelectQueryBuilder
{
protected:
    SqlSelectQuery ssq;
public:
    SqlSelectQueryBuilder()
    {
        ssq.name = "SELECT ";
    }
    SqlSelectQueryBuilder& AddColumn(string _column)
    {
        ssq.column.push_back(_column);
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(string _bd)
    {
        ssq.bd = _bd;
        return *this;
    }
    SqlSelectQueryBuilder& AddWhere(string where_parametr, string where_value)
    {
        string _sign = "=";
        //map<string, string>where_f = { where_parametr, where_value };
        map<string, string>where_f;
        where_f.emplace(where_parametr, where_value);
        ssq.where_sing.emplace(where_f, _sign);
        
        return *this;
    }
    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept
    {

        ssq.column.insert(ssq.column.end(), columns.begin(), columns.end());

        return *this;
    }
    SqlSelectQueryBuilder& AddWheres(const std::map<string, string>& kv) noexcept
    {
        map<string, string>where_f;
        string _sign = "=";
        for (const auto& wh : kv)
        {
            where_f.emplace(wh);
        }
        ssq.where_sing.emplace(where_f, _sign);
        return *this;
    }
    SqlSelectQuery BuildQuery()
    {
        
        return ssq;
    }
};

class AdvancedSqlSelectQueryBuilder : public SqlSelectQueryBuilder
{
public:

    AdvancedSqlSelectQueryBuilder& WhereSign(string where_parametr, string _sign, string where_value)
    {
        //ssq.sign = _sign;
        map<string, string>where_f;
        where_f.emplace(where_parametr, where_value);
        ssq.where_sing.emplace(where_f, _sign);
        
        return *this;
    }

};