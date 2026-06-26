#include "um_socket.h"

#include "um_log.h"
#include "um_os.h"
#include "um_ril.h"

#define SERVER_IP "112.125.89.8"
#define SERVER_PORT "42091"

#define BUFFER_SIZE 2048
#define MSG "hello"

static void tcp_client_status_callback(int socket, um_socket_status status, int arg)
{
    int sent_len = 0;
    if(status == UM_TCP_SENT)
    {
        sent_len = arg;
        UM_LOG_ERROR("status_callback sock_num:%d, status:%d, arg:%d", socket, status, sent_len);
    }
}

int tcp_client_demo(void)
{
    int sockfd;
    struct addrinfo hints, *addr_list;
    char recv_buffer[BUFFER_SIZE];
    int ret;
    fd_set rset, wset, eset;
    um_cereg_state_t cereg;
    struct timeval tv;

    while (1)
    {
        um_ril_get_cereg_state(&cereg);
        um_log_printf(3, "%d check \n", cereg.state);
        if (cereg.state == 1)
            break;
        osDelay(1000);
    }
    // 设置服务器地址
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    
    if (getaddrinfo(SERVER_IP, SERVER_PORT, &hints, &addr_list) != 0) {
        return -1;
    }
    // 创建TCP socket
    sockfd = (int) socket(addr_list->ai_family, addr_list->ai_socktype,
                           addr_list->ai_protocol);
    if (sockfd < 0) {
        UM_LOG_ERROR("TCP socket creation failed\n");
        ret = -2;
        freeaddrinfo(addr_list);
        return ret;
    }
    UM_LOG_ERROR("TCP socket created successfully, fd: %d\n", sockfd);

    if (connect(sockfd, addr_list->ai_addr, addr_list->ai_addrlen) != 0) {
        ret = -4;
        freeaddrinfo(addr_list);
        closesocket(sockfd);
        sockfd = -1;
        return ret;
    }
    ret = um_socket_callback_set(sockfd, NULL, tcp_client_status_callback);
    if(ret != 0)
    {
        UM_LOG_ERROR("callback set fail");
    }
    UM_LOG_ERROR("connecting to TCP server %s:%s\n", SERVER_IP, SERVER_PORT);
    freeaddrinfo(addr_list);
    addr_list = NULL;

    FD_ZERO(&rset);
    FD_ZERO(&wset);
    FD_SET(sockfd, &rset);
    FD_SET(sockfd, &wset);
    tv.tv_sec = 8;
    tv.tv_usec = 0;
    ret = select(sockfd+1, &rset, &wset, NULL, &tv);
    if (ret <= 0)
    {
        UM_LOG_ERROR("connect error by select judge\r\n");
        closesocket(sockfd);
        sockfd = -1;
        return -1;
    }

    ret = send(sockfd, MSG, strlen(MSG), 0);
    if (ret < 0) {
        UM_LOG_ERROR("TCP send failed\n");
        closesocket(sockfd);
        sockfd = -1;
        return -3;
    }
    UM_LOG_ERROR("Sent %d bytes: %s\n", ret, MSG);
    while (1)
    {
        FD_ZERO(&rset);
        FD_ZERO(&eset);
        FD_SET(sockfd, &rset);
        FD_SET(sockfd, &eset);
        UM_LOG_ERROR("um_socket_select\n");
        ret = select(sockfd+1, &rset, NULL, &eset, NULL);

        if(ret > 0)
        {
            if (FD_ISSET(sockfd, &rset))
            {
                memset(recv_buffer, 0, sizeof(recv_buffer));
                ret = recv(sockfd, recv_buffer, sizeof(recv_buffer) - 1, 0);
                if (ret > 0) {
                    UM_LOG_ERROR("Received %d bytes: %s\n", ret, recv_buffer);
                    if (strcmp(recv_buffer, "quit") == 0)
                    {
                        UM_LOG_ERROR("tcp quit\n");
                        break;
                    }
                    send(sockfd, recv_buffer, strlen(recv_buffer), 0);
                }
                else if (ret < 0) {
                    UM_LOG_ERROR("TCP receive failed\n");
                    break;
                }
            }            
            if(FD_ISSET(sockfd, &eset))
            {
                UM_LOG_ERROR("select break, ret = %d\n", ret);
                break;
            }
        }
        else {
            UM_LOG_ERROR("select error  %d, need close\n", ret);
            break;
        }
    }

    closesocket(sockfd);
    UM_LOG_ERROR("TCP client demo completed\n");

    return 0;
}
