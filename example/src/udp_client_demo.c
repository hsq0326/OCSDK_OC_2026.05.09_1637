#include "um_socket.h"
#include "um_log.h"
#include "um_os.h"

#define SERVER_IP "112.125.89.8"
#define SERVER_PORT 45829
#define BUFFER_SIZE 24
int udp_client_demo(void)
{
    int sockfd;
    struct sockaddr_in sa;
    char send_buffer[BUFFER_SIZE] = "Hello UDP Server!";
    char recv_buffer[BUFFER_SIZE];
    socklen_t addr_len = sizeof(sa);
    int ret;

    // 创建UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd < 0) {
        UM_LOG_ERROR("UDP socket creation failed\n");
        return -1;
    }
    UM_LOG_ERROR("UDP socket created successfully, fd: %d\n", sockfd);

    // 设置服务器地址

    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = lwip_htons(SERVER_PORT);//;sa
    sa.sin_addr.s_addr = inet_addr(SERVER_IP);
    // 发送数据到服务器
    ret = sendto(sockfd, send_buffer, strlen(send_buffer), 0,
                          (struct sockaddr*)&sa, addr_len);
    if (ret < 0) {
        UM_LOG_ERROR("UDP sendto failed\n");
        um_socket_close(sockfd);
        return -1;
    }
    UM_LOG_ERROR("UDP sent %d bytes: %s\n", ret, send_buffer);

    // 接收服务器响应
    memset(recv_buffer, 0, sizeof(recv_buffer));
    osDelay(5000);
    ret = recvfrom(sockfd, recv_buffer, sizeof(recv_buffer) - 1, 0,
                            (struct sockaddr*)&sa, &addr_len);
    if (ret > 0) {
        recv_buffer[ret] = '\0';
        UM_LOG_ERROR("UDP received %d bytes: %s\n", ret, recv_buffer);
        UM_LOG_ERROR("From server: %s:%d\n", inet_ntoa(sa.sin_addr), ntohs(sa.sin_port));
    } else {
        UM_LOG_ERROR("UDP receive failed or timeout\n");
    }

    // 关闭socket
    closesocket(sockfd);
    UM_LOG_ERROR("UDP client demo completed\n");

    return 0;
}
