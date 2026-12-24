/* What only Android has; the app's own part of it is android/java's Game.java. */
#ifndef PHONE_H
#define PHONE_H
void phone_rate(int hz);                    /* the screen's pictures a second; 0: as it likes, 1000: the most */
int phone_share(const char *text);          /* asks where to send it; 0: can't */
#endif
