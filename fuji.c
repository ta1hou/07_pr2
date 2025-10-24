#include "fuji.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Mediator* Mediator_create() {
    Mediator* m = malloc(sizeof(Mediator));
    m->channelCount = 0;
    for (int i = 0; i < MAX_CHANNELS; i++) m->channels[i] = NULL;
    return m;
}

void Mediator_destroy(Mediator* m) {
    for (int i = 0; i < m->channelCount; i++) {
        free(m->channels[i]);
    }
    free(m);
}

Channel* Mediator_getChannel(Mediator* m, const char* name) {
    for (int i = 0; i < m->channelCount; i++) {
        if (strcmp(m->channels[i]->name, name) == 0)
            return m->channels[i];
    }
    return NULL;
}

Channel* Mediator_addChannel(Mediator* m, const char* name) {
    if (m->channelCount >= MAX_CHANNELS) return NULL;
    Channel* c = malloc(sizeof(Channel));
    strcpy(c->name, name);
    c->userCount = 0;
    m->channels[m->channelCount++] = c;
    return c;
}

User* User_create(Mediator* m, const char* name) {
    User* u = malloc(sizeof(User));
    strcpy(u->name, name);
    u->channel = NULL;
    u->mediator = m;
    return u;
}

void User_joinChannel(User* u, const char* channelName) {
    Channel* c = Mediator_getChannel(u->mediator, channelName);
    if (!c) c = Mediator_addChannel(u->mediator, channelName);
    if (c->userCount < MAX_USERS) {
        c->users[c->userCount++] = u;
        u->channel = c;
        printf("[%s] joined channel %s\n", u->name, c->name);
    }
}

void User_leaveChannel(User* u) {
    if (!u->channel) return;
    Channel* c = u->channel;
    for (int i = 0; i < c->userCount; i++) {
        if (c->users[i] == u) {
            for (int j = i; j < c->userCount - 1; j++)
                c->users[j] = c->users[j + 1];
            c->userCount--;
            break;
        }
    }
    printf("[%s] left channel %s\n", u->name, c->name);
    u->channel = NULL;
}

void User_sendMessage(User* u, const char* message) {
    if (!u->channel) {
        printf("[%s] not in a channel\n", u->name);
        return;
    }
    for (int i = 0; i < u->channel->userCount; i++) {
        User* target = u->channel->users[i];
        if (target != u)
            printf("[%s -> %s]: %s\n", u->name, target->name, message);
    }
}

void User_privateMessage(User* from, const char* toName, const char* message) {
    for (int i = 0; i < from->mediator->channelCount; i++) {
        Channel* c = from->mediator->channels[i];
        for (int j = 0; j < c->userCount; j++) {
            if (strcmp(c->users[j]->name, toName) == 0) {
                printf("[PM %s -> %s]: %s\n", from->name, toName, message);
                return;
            }
        }
    }
    printf("[PM ERROR] user %s not found\n", toName);
}

void User_listUsers(User* u) {
    if (!u->channel) return;
    printf("Users in %s:\n", u->channel->name);
    for (int i = 0; i < u->channel->userCount; i++) {
        printf("- %s\n", u->channel->users[i]->name);
    }
}
