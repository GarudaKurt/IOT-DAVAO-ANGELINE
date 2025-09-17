#ifndef __CONFIGFIREBASE__H
#define __CONFIGFIREBASE__H

class ConfigFirebase {
public:
  void initFirebase();
  void sendFirebaseData(const char * message = NULL);
private:
  ConfigFirebase();
  ~ConfigFirebase();

};
#endif