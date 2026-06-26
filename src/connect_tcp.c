#include "connect_tcp.h"
#include "comm.h"
#include "connect_mqtt.h"
#include "tinysyscfg.h"
#include "event_log.h"
#include "db.h"

#include "um_socket.h"
// #include "um_log.h"
// #include "um_os.h"
// #include "um_ril.h"
// #include "um_sys.h"
// #include "time.h"
// #include "um_sim.h"
// #include "um_oc_version.h"
#include "um_rtc.h"
#include "sscanf_s.h"
// #include "lwip_adapter/lwip_public.h"

#if (MQTT)

#define TAG "CONNECT_TCP"

int socket_id = 0;

// static const char *TAG = "tcp";

//TCP基本接口封装,不是通用接口函数，请勿放入此文件，避免以后移植依赖性问题，有复杂逻辑判断之类的函数，可以放入TCP_MSG.H头文件
//==========================================================================================================================================


static int mSocketfd = -1;
char mServerName[64];           // 提供重连时参数
// int mServerPort;             // 提供重连时参数
char mServerPort[12];           // 提供重连时参数
int tcp_is_connected=0;         // TCP 0没连上，1连上了
extern bool g_restart_flag;

// #define SERVER_IP "203.195.207.169"
// #define SERVER_PORT "6010"

// static unsigned int GetTickCount()
// {
// 	struct timeval tv;
// 	struct timezone tz;
// 	gettimeofday(&tv, &tz);
// 	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
// }
static unsigned int GetTickCount(void)
{
	uint64_t current_sec;
    int32_t current_timezone;
	current_sec = um_rtc_get_current_time();
    current_timezone = um_rtc_get_timezone();
    // UM_DEBUG("current_sec %llu", current_sec);
    // UM_DEBUG("current_timezone %d", current_timezone);
	return (current_sec * 1000 + current_timezone / 1000);
}

static void connect_tcp_status_callback(int socket, um_socket_status status, int arg)
{
    int sent_len = 0;
    // UM_DEBUG("1111 status_callback sock_num:%d, status:%d, arg:%d", socket, status, sent_len);
    if(status == UM_TCP_SENT)
    {
        sent_len = arg;
        UM_DEBUG("status_callback sock_num:%d, status:%d, arg:%d", socket, status, sent_len);
    }
}
// #define MSG "{\"SN\":\"862415070071706\",\"resource\":\"connection\",\"data\":{\"version\":\"1\",\"versionCode\":\"V0.1.0.1.2\",\"doorCount\":1,\"ModelName\":\"UMA223-H7\",\"ipAddress\":\"192.168.6.147\",\"commType\":\"MQTT\"},\"sign\":\"e1ea54b4a9c28e64941831d6ea26e14c\",\"timestamp\":\"23\"}\r\n"
int  tcp_socket_init (char *addr,char *port)
{
    int ret;
    // struct sockaddr_in sin;
    // struct hostent *server;
    struct addrinfo hints, *addr_list;
    // int flags;
    #if (DEBUG)
    // UM_DEBUG("tcp_socket_init ------ mSocketfd:%d\n", mSocketfd);
    #endif
    if (mSocketfd > 0)
    {
        closesocket(mSocketfd);
        mSocketfd = -1;
    }

    // mSocketfd = socket(AF_INET, SOCK_STREAM, 0);
    // flags = fcntl(mSocketfd, F_GETFL, 0);              // Get socket flags
    // fcntl(mSocketfd, F_SETFL, flags | 04000/*O_NONBLOCK*/);   // Add non-blocking flag

    // flags = 1;
    // ret = setsockopt(mSocketfd, IPPROTO_TCP, TCP_NODELAY, (char *)&flags, sizeof(flags));
    // if (ret == -1) {
    //     // fprintf(stderr,"############################  Couldn't setsockopt(TCP_NODELAY)\n");
    //     UM_DEBUG("############################  Couldn't setsockopt(TCP_NODELAY)\n");
    //     return -1;//exit(-1);
    // }

#if 0
    server = gethostbyname(addr);
    if (server == NULL) {
        fprintf(stderr, "ERROR, no such host as %s\n", addr);
        return -2;
    }

    /* build the server's Internet address */
    memset((char *)&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    memcpy((char *)&sin.sin_addr.s_addr, (char *)server->h_addr, server->h_length);
    sin.sin_port = htons(port);

    ret = connect(mSocketfd, (struct sockaddr *)&sin, sizeof(sin));
#else
    // 设置服务器地址
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    
    if (getaddrinfo(addr, port, &hints, &addr_list) != 0) {
        return -1;
    }
    // 创建TCP socket
    mSocketfd = (int) socket(addr_list->ai_family, addr_list->ai_socktype,
                           addr_list->ai_protocol);
    if (mSocketfd < 0) {
        UM_DEBUG("TCP socket creation failed\n");
        ret = -2;
        return ret;
    }
    #if (DEBUG)
    UM_DEBUG("TCP socket created successfully, fd: %d\n", mSocketfd);
    #endif
    // if (connect(mSocketfd, addr_list->ai_addr, addr_list->ai_addrlen) != 0) {
    //     ret = 0;
    //     return ret;
    // }
    if (connect(mSocketfd, addr_list->ai_addr, addr_list->ai_addrlen) != 0) {
        ret = -1;
        UM_DEBUG("connect to fail\n");
        return ret;
    }
#endif
#if 1
    // if(ret == 0)
    {
        ret = um_socket_callback_set(mSocketfd, NULL, connect_tcp_status_callback);
        if(ret != 0)
        {
            UM_DEBUG("callback set fail");
            return ret;
        }
        UM_DEBUG("Connected to TCP server %s:%s\n", addr, port);
        // UM_DEBUG("Connected to TCP server %s:%s\n", SERVER_IP, SERVER_PORT);
        freeaddrinfo(addr_list);
        #if (DEBUG)
            UM_DEBUG("========CONNECT %s:%s SUCCESS, mSocketfd:%d\n",addr,port, mSocketfd);
        #endif

        if(mServerName!=addr)
        strcpy(mServerName,addr);
        strcpy(mServerPort,port);
        tcp_is_connected=1;

        // int recv_len = 0;
        // char recv_data[COMMBUFLEN_MAX_TCP] = {};

        // recv_len = tcp_socket_recv(recv_data, 5000);
        // if (recv_len > 0)
        // {
        //     #if 1//(DEBUG)
        //         UM_DEBUG("recv:[%d]%s\n", recv_len, recv_data);
        //     #endif
        //     // ret = decode_result_data(recv_data);
        // }
        ret = 0;
        // ret = get_connection_result();        
    }
#else
    if (errno == EINPROGRESS)
    {
        int times = 0;
        while (times++ < 5)
        {
            fd_set rfds, wfds;
            struct timeval tv;

            //printf("errno = %d\n", errno);
            FD_ZERO(&rfds);
            FD_ZERO(&wfds);
            FD_SET(mSocketfd, &rfds);
            FD_SET(mSocketfd, &wfds);

            /* set select() time out */
            tv.tv_sec = 0;
            tv.tv_usec = 200 * 1000;
            int selres = select(mSocketfd + 1, &rfds, &wfds, NULL, &tv);
            switch (selres)
            {
                case -1:
                    //printf("select error\n");
                    ret = -1;
                    break;
                case 0:
                    //printf("select time out\n");
                    ret = -1;
                    break;
                default:
                    if (FD_ISSET(mSocketfd, &rfds) || FD_ISSET(mSocketfd, &wfds))
                    {
                        // connect(mSocketfd, (struct sockaddr *)&sin, sizeof(sin));
                        connect(mSocketfd, addr_list->ai_addr, addr_list->ai_addrlen);
                        int err = errno;
                        if (err == EISCONN)  //已经建立连接
                        {
                            #if 1//(DEBUG)
                                UM_DEBUG("connect  errno = %d\n       The connection is complete!!\n", errno);
                            #endif
                            ret = 0;
                        }
                        else
                        {
                            #if 1//(DEBUG)
                                UM_DEBUG("connect  errno = %d\n       Connecting!!\n", errno);
                            #endif
                            ret = -errno;   //错误码都是大于0的数，所以我取反，让他返回一个负数
                        }
                    }
                    else
                    {
                        #if(DEBUG)
                            UM_DEBUG("haha\n");
                        #endif
                    }
            }

            if (-1 != selres && (ret != 0))
            {
                //printf("check connect result again... %d\n", times);
                continue;
            }
            else
            {
                #if 1//(DEBUG)
                    UM_DEBUG("========CONNECT %s:%d SUCCESS\n",addr,port);
                #endif
                if(mServerName!=addr)
                strcpy(mServerName,addr);
                // memcpy(mServerName,addr,strlen(addr));
                // mServerPort = port;
                strcpy(mServerPort,port);
                tcp_is_connected=1;
                break;
            }
        }
    }
#endif
    UM_DEBUG("%s,end........ret:%d\n",__func__,ret);
    return ret;
}

int  tcp_socket_send (char *data, int datalen, int timeoutMS)
{
    int sendLen = 0;
    int count = 5;
    char *buf=NULL;
    #if (DEBUG)
    UM_DEBUG("%s,tcp_is_connected:%d, datalen:%u,\n",__func__,tcp_is_connected, datalen);
    #endif
    if(tcp_is_connected == 0)
    {
        if(TCP_SOCK(reconnect)()!=0)
            return -1;
    }
    do{
        if(datalen > 0)
        {
            buf=malloc(datalen+3);
            memset(buf,0,datalen+3);
        }
        sprintf(buf,"%s\r\n",data);
        sendLen = Send2TCPSvr(mSocketfd,buf,datalen+2,timeoutMS);
    #if 1//(DEBUG)
        UM_DEBUG("%s ----- sendLen:%d,count:%d \n",__func__, sendLen, count);
    #endif
        if(sendLen<0)
            TCP_SOCK(reconnect)();
        if(count<5)
        {
            UM_DEBUG("reconnect count:%d\n",count);
        }   
    }
    while(sendLen < 0  && count--);
    // UM_DEBUG("timeoutMS:%u, mSocketfd:%d\n", timeoutMS, mSocketfd);
    // if(datalen > 0)
    // {
    //     buf=malloc(datalen+3);
    //     memset(buf,0,datalen+3);
    // }
    // sprintf(buf,"%s\r\n",data);
    // sendLen = send(mSocketfd, buf, datalen+2, 0);
    // if (sendLen < 0) {
    //     UM_DEBUG("TCP send failed\n");
    //     return -3;
    // }
    // UM_DEBUG("Sent %d bytes: %s\n", sendLen, buf);
    if(buf!=NULL)
        free(buf);
    return sendLen;
}
int Send2TCPSvr(int socketfd,char *data, int datalen, int timeoutMS)
{
	int sendLen = 0;
	int len = 0;
	int count = 0;
    // fd_set rset, wset, eset;
    // int ret;
    // osDelay(100);
    // FD_ZERO(&rset);
    // FD_ZERO(&wset);
    // FD_ZERO(&eset);
    // FD_SET(socketfd, &rset);
    // FD_SET(socketfd, &eset);
    // UM_DEBUG("um_socket_select\n");
    // ret = select(socketfd+1, &rset, &wset, &eset, NULL);
    // if(ret > 0)
    {
        // if (FD_ISSET(socketfd, &rset))
        {
            sendLen = send(socketfd, data, datalen, 0x0/*MSG_NOSIGNAL*/);
            #if (DEBUG)
                UM_DEBUG("send[%d]:%s\n",  sendLen,(char *)data);
            #endif
            if (sendLen < 0)
            {
                #if (DEBUG)
                    UM_DEBUG("send failed\n");
                #endif
                tcp_is_connected = 0;
                return -1;
            }
            #if (DEBUG)
            UM_DEBUG("send sendLen:%u\n", sendLen);
            #endif
            while (sendLen < datalen)  //发送的数据小于要发送的，需再次发送
            {
                len = send(socketfd, (char*)data + sendLen, datalen - sendLen, 0x0/*MSG_NOSIGNAL*/);
                if (len > 0)
                {
                    sendLen += len;
                }
                count++;
                if (count >= (timeoutMS / 10))		//超时退出
                {
                    break;
                }
                else
                {
                    osDelay(2);
                }
            }
        }
    }
	osDelay(2);
	return sendLen;
}

int  tcp_socket_recv (char *data,int timeoutMS)
{

	int recv_len = 0;
    static uint8_t error_count = 0;
	if(tcp_is_connected==0)
    {
        if(TCP_SOCK(reconnect)()!=0)
            return -1;
    }
	recv_len =  recvTCPSvr(mSocketfd, data, timeoutMS);
	if(recv_len == -1)
	{
        #if 1//(DEBUG)
		    UM_DEBUG("should reset connect !!!\r\n");
        #endif
		if (TCP_SOCK(reconnect)()!=0)
		{
            #if 1//(DEBUG)
		        UM_DEBUG("reconnect filed\n");
            #endif
		    return -1;
		}
        if(error_count++ > 5)
        {
            #if 1//(DEBUG)
            UM_DEBUG("tcp_socket_recv----------g_restart_flag is true.\r\n");
            #endif
            g_restart_flag = true;
            error_count = 0;
        }
	}
    return recv_len;
}
int recvTCPSvr(int socketfd,char *data, uint32_t timeoutMS)
{
	int len = 0;
	struct timeval waitd;
	int waitingChars = 0;
	uint32_t startTime = 0;
	fd_set readset;

	startTime = GetTickCount();
	waitd.tv_sec = 0;
	waitd.tv_usec = 10 * 1000;
    // UM_DEBUG("startTime == %u\r\n",startTime);
	while ((GetTickCount() - startTime) < timeoutMS)
	{
		FD_ZERO(&readset);
		FD_SET(socketfd, &readset);
		waitingChars = select(socketfd+1, &readset, NULL, NULL, &waitd);
    #if 1//(DEBUG)
		UM_DEBUG("waitingChars == %d\r\n",waitingChars);
    #endif
		if (waitingChars > 0)
		{
			len = recv(socketfd, data, COMMBUFLEN_MAX_TCP, 0);
			if(len > 0)
			{
			    break;
			}
			else if(len == 0 ||((len < 0 ) && (errno!=EINTR)) )
			{
                #if(DEBUG)
			        UM_DEBUG("socket disconnect !! Service close network!!!  len:%d errno:%d\r\n",len,errno);
                #endif
			    len = -1;
			    break;
			}
			else   //EINTR  中断信号  ,不影响
			   len = 0;
		}
		osDelay(1);
	}
	return len;
}
int  tcp_socket_reconnect(void)
{
    TCP_SOCK(close)();
    return TCP_SOCK(init)(mServerName,mServerPort);
}

void tcp_socket_close(void)
{
    if(mSocketfd>0)
    {
        shutdown(mSocketfd, 0);//调用此函数，更有效的断开socket连接
        closesocket(mSocketfd);
        mSocketfd=-1;
        tcp_is_connected=0;
    }
}

#endif