#ifndef FUJI_H
#define FUJI_H

#define MAX_USERS 10
#define MAX_CHANNELS 5
#define NAME_LEN 32
#define MSG_LEN 128

typedef struct User User;
typedef struct Mediator Mediator;
typedef struct Channel Channel;

struct User {
    char name[NAME_LEN];
    Channel* channel;
    Mediator* mediator;
};

struct Channel {
    char name[NAME_LEN];
    User* users[MAX_USERS];
    int userCount;
};

struct Mediator {
    Channel* channels[MAX_CHANNELS];
    int channelCount;
};

Mediator* Mediator_create();
void Mediator_destroy(Mediator* m);
Channel* Mediator_getChannel(Mediator* m, const char* name);
Channel* Mediator_addChannel(Mediator* m, const char* name);

User* User_create(Mediator* m, const char* name);
void User_joinChannel(User* u, const char* channelName);
void User_leaveChannel(User* u);
void User_sendMessage(User* u, const char* message);
void User_privateMessage(User* from, const char* toName, const char* message);
void User_listUsers(User* u);

#endif
