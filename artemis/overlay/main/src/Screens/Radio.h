#pragma once
#include "DeckState.h"
const char* radioPhase();
void radioIdle();
void radioStop();
void radioRelease();
void radioUse(bool enable);
void radioCommand(const char* msg);
void radioSerial(const char* line,unsigned len);
void radioPoll(DeckState& state);
bool radioQuery(const char* ticket);
const char* field(int index);
bool wireless();

void weatherMode(bool);
bool weatherLive();
const char* weatherField(int);
