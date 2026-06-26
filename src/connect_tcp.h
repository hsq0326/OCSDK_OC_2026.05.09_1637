#ifndef __CONNECT_TCP_H__
#define __CONNECT_TCP_H__
#ifdef __cplusplus
extern "C" {
#endif

#if 1//(MQTT)
#include "stdint.h"
#include <string.h>
#include <stdio.h>
#define TCP_SOCK(x) tcp_socket_##x
//TCP基本接口封装,不是通用接口函数，请勿放入此文件，避免以后移植依赖性问题，有复杂逻辑判断之类的函数，可以放入TCP_MSG.H头文件
//==========================================================================================================================================


// int  tcp_socket_init(char *addr,int port);
int  tcp_socket_init (char *addr,char *port);
int  tcp_socket_send (char *data, int datalen, int timeoutMS);
int  tcp_socket_recv (char *data,int timeoutMS);
int  tcp_socket_reconnect(void);
void tcp_socket_close(void);


#define COMMBUFLEN_MAX_TCP		1500


int Send2TCPSvr(int socketfd,char *data, int datalen, int timeoutMS);
int recvTCPSvr(int socketfd,char *data, uint32_t timeoutMS);

#endif

#ifdef __cplusplus
}
#endif

#endif