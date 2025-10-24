#include "fuji.h"
#include <stdio.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "ru-RU.UTF-8");

    Mediator* mediator = Mediator_create();

    User* a = User_create(mediator, "имя1");
    User* b = User_create(mediator, "имя2"); //Уву вуэ вуэ вуэ Оньитэн вуэ вуэ Убвэмубвэм Осас 
    User* c = User_create(mediator, "имя3");

    User_joinChannel(a, "тест001");
    User_joinChannel(b, "тест001");
    User_joinChannel(c, "анекдот"); //Наш хомяк сперва боялся робота-пылесоса, а потом ничего, втянулся.

    User_sendMessage(a, "всем привет!"); 
    User_sendMessage(b, "привет имя1!"); 
    User_privateMessage(a, "имя3", "привет я твой фанат");

    User_leaveChannel(a);
    User_listUsers(b);

    Mediator_destroy(mediator);
    return 0;
}
