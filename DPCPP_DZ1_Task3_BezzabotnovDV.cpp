// DPCPP_DZ1_Task3_BezzabotnovDV.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "adv_sql_query_builder.h"

void send_select_query(const SqlSelectQuery& ssq)
{
    string query;
    query = ssq.name;
    if (ssq.column.empty())
        query = query + "* ";
    else
    {
        for (auto col = ssq.column.begin(); col != ssq.column.end(); col++)
        {
            query = query + *col + (col != ssq.column.end() - 1 ? ", " : " ");
        }
    }
    query = query + "FROM " + ssq.bd + " WHERE ";

    int i = 0;
    for (auto wh = ssq.where_sing.begin(); wh != ssq.where_sing.end(); ++wh)
    {
        string param;
        string volum;
        map<string, string> param_volum = wh->first;
        for (auto& pv : param_volum)
        {
            param = pv.first;
            volum = pv.second;
        }
        query = query + param + wh->second + volum + (i != ssq.where_sing.size() - 1 ? " AND " : "");
        i++;
    }
    query = query + ";";
    cout << query << endl;
}

int main()
{
    SqlSelectQueryBuilder query_builder;
    query_builder.AddColumn("name").AddColumn("phone");
    query_builder.AddFrom("students");
    query_builder.AddWhere("id", "42").AddWhere("name", "John");

    send_select_query(query_builder.BuildQuery());

    SqlSelectQueryBuilder query_builder_2;
    vector<string> vec_columns{ "name", "age", "course" };
    map<string, string> where_map = {
            {"id", "67"},
            {"name", "John"}
    };
    query_builder_2.AddColumns(vec_columns);
    query_builder_2.AddFrom("students");
    query_builder_2.AddWheres(where_map);

    send_select_query(query_builder_2.BuildQuery());

    AdvancedSqlSelectQueryBuilder query_builder_adv;
    query_builder_adv.AddColumn("name").AddColumn("phone");
    query_builder_adv.AddFrom("students");
    query_builder_adv.WhereSign("id", ">", "78").AddWhere("name", "Mark");

    send_select_query(query_builder_adv.BuildQuery());


    /*static_assert(query_builder.BuildQuery(),
        "SELECT name, phone FROM students WHERE id=42 AND name=John;");*/

    return 0;
}
