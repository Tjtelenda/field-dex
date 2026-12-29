#include "Radio.h"
// Standalone Field Walk edition. No household relay or stored LAN credentials.
void radioIdle(){}
void radioStop(){}
void radioRelease(){}
bool wireless(){return false;}
void weatherMode(bool){}
bool weatherLive(){return false;}
const char* weatherField(int){return "";}
