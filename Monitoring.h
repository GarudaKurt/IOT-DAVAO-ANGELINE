#ifndef __MONITORING__H
#define __MONITORING__H
class Monitoring {
public:
  void initDisplay();
  void initMPU();
  void showIcon( const char *message);
  float fallingStatus();
private:
  Monitoring();
  ~Monitoring();
};

#endif