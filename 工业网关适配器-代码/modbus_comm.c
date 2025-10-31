#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <pthread.h>

// PLC配置
#define PLC_IP        "192.168.2.200"
#define PLC_PORT      8401
#define DEVICE_ADDR   0x01

// Modbus功能码
#define READ_DI       0x02    // 读离散输入
#define READ_DO       0x01    // 读线圈状态
#define CONTROL_DO    0x05    // 写单个线圈
#define SET_SINGLE_REG 0x06   // 写单个寄存器

// 寄存器地址
#define LAMPS_START_ADDR  0x1802  // 灯起始地址（DO3）
#define CONVEYOR_ADDR     0x1800  // 传送带（index 1）
#define ROBOT_ARM_ADDR    0x1801  // 机械臂（index 0）
#define CONTROL_MODE_ADDR 0x3300  // 控制方式寄存器

// 常量定义
#define ON_COMMAND    0xFF00   // 开指令
#define OFF_COMMAND   0x0000   // 关指令
#define MODE_MANUAL   0x0000   // 手动模式
#define MODE_AUTO     0x0001   // 自动模式
#define TIMEOUT_MS    1000     // 超时时间1秒
#define TOTAL_LAMPS   3        // 灯数量（DO3、4、5共3个）

// 全局变量声明（在主模块中定义）
extern int plc_sock;
extern int robot_arm_state;
extern int conveyor_state;
extern int lamp_states[TOTAL_LAMPS];
extern int control_mode;
extern pthread_mutex_t plc_mutex;

// CRC计算表
static const uint16_t crc16_table[256] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440,
    0xCC01, 0x0CC0, 0x0D80, 0xCD41, 0x0F00, 0xCFC1, 0xCE81, 0x0E40,
    0x0A00, 0xCAC1, 0xCB81, 0x0B40, 0xC901, 0x09C0, 0x0880, 0xC841,
    0xD801, 0x18C0, 0x1980, 0xD941, 0x1B00, 0xDBC1, 0xDA81, 0x1A40,
    0x1E00, 0xDEC1, 0xDF81, 0x1F40, 0xDD01, 0x1DC0, 0x1C80, 0xDC41,
    0x1400, 0xD4C1, 0xD581, 0x1540, 0xD701, 0x17C0, 0x1680, 0xD641,
    0xD201, 0x12C0, 0x1380, 0xD341, 0x1100, 0xD1C1, 0xD081, 0x1040,
    0xF001, 0x30C0, 0x3180, 0xF141, 0x3300, 0xF3C1, 0xF281, 0x3240,
    0x3600, 0xF6C1, 0xF781, 0x3740, 0xF501, 0x35C0, 0x3480, 0xF441,
    0x3C00, 0xFCC1, 0xFD81, 0x3D40, 0xFF01, 0x3FC0, 0x3E80, 0xFE41,
    0xFA01, 0x3AC0, 0x3B80, 0xFB41, 0x3900, 0xF9C1, 0xF881, 0x3840,
    0x2800, 0xE8C1, 0xE981, 0x2940, 0xEB01, 0x2BC0, 0x2A80, 0xEA41,
    0xEE01, 0x2EC0, 0x2F80, 0xEF41, 0x2D00, 0xEDC1, 0xEC81, 0x2C40,
    0xE401, 0x24C0, 0x2580, 0xE541, 0x2700, 0xE7C1, 0xE681, 0x2640,
    0x2200, 0xE2C1, 0xE381, 0x2340, 0xE101, 0x21C0, 0x2080, 0xE041,
    0xA001, 0x60C0, 0x6180, 0xA141, 0x6300, 0xA3C1, 0xA281, 0x6240,
    0x6600, 0xA6C1, 0xA781, 0x6740, 0xA501, 0x65C0, 0x6480, 0xA441,
    0x6C00, 0xACC1, 0xAD81, 0x6D40, 0xAF01, 0x6FC0, 0x6E80, 0xAE41,
    0xAA01, 0x6AC0, 0x6B80, 0xAB41, 0x6900, 0xA9C1, 0xA881, 0x6840,
    0x7800, 0xB8C1, 0xB981, 0x7940, 0xBB01, 0x7BC0, 0x7A80, 0xBA41,
    0xBE01, 0x7EC0, 0x7F80, 0xBF41, 0x7D00, 0xBDC1, 0xBC81, 0x7C40,
    0xB401, 0x74C0, 0x7580, 0xB541, 0x7700, 0xB7C1, 0xB681, 0x7640,
    0x7200, 0xB2C1, 0xB381, 0x7340, 0xB101, 0x71C0, 0x7080, 0xB041,
    0x5000, 0x90C1, 0x9181, 0x5140, 0x9301, 0x53C0, 0x5280, 0x9241,
    0x9601, 0x56C0, 0x5780, 0x9741, 0x5500, 0x95C1, 0x9481, 0x5440,
    0x9C01, 0x5CC0, 0x5D80, 0x9D41, 0x5F00, 0x9FC1, 0x9E81, 0x5E40,
    0x5A00, 0x9AC1, 0x9B81, 0x5B40, 0x9901, 0x59C0, 0x5880, 0x9841,
    0x8801, 0x48C0, 0x4980, 0x8941, 0x4B00, 0x8BC1, 0x8A81, 0x4A40,
    0x4E00, 0x8EC1, 0x8F81, 0x4F40, 0x8D01, 0x4DC0, 0x4C80, 0x8C41,
    0x4400, 0x84C1, 0x8581, 0x4540, 0x8701, 0x47C0, 0x4680, 0x8641,
    0x8201, 0x42C0, 0x4380, 0x8341, 0x4100, 0x81C1, 0x8081, 0x4040
};

// 计算CRC16校验
uint16_t calculate_crc(uint8_t *data, size_t length) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; i++) {
        crc = (crc >> 8) ^ crc16_table[(crc ^ data[i]) & 0xFF];
    }
    return crc;
}

// 设置socket超时
int set_socket_timeout(int sockfd, int timeout_ms) {
    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;
    
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("设置接收超时失败");
        return -1;
    }
    
    if (setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) {
        perror("设置发送超时失败");
        return -1;
    }
    
    return 0;
}

// 连接到PLC
int connect_to_plc() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("创建套接字失败");
        return -1;
    }

    if (set_socket_timeout(sock, TIMEOUT_MS) < 0) {
        close(sock);
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PLC_PORT);
    
    if (inet_pton(AF_INET, PLC_IP, &server_addr.sin_addr) <= 0) {
        perror("无效IP地址");
        close(sock);
        return -1;
    }

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("连接PLC失败");
        close(sock);
        return -1;
    }
    
    printf("✅ 成功连接到PLC: %s:%d\n", PLC_IP, PLC_PORT);
    return sock;
}

// Modbus事务处理
int modbus_transaction(int sock, uint8_t *request, size_t req_len, uint8_t *response, size_t *resp_len) {
    if (send(sock, request, req_len, 0) != (ssize_t)req_len) {
        perror("发送失败");
        return -1;
    }
    
    uint8_t header[255];
    size_t recv_len = recv(sock, header, sizeof(header), 0);
    if (recv_len <= 0) {
        perror("接收响应头失败");
        return -1;
    }
    
    memcpy(response, header, recv_len);
    *resp_len = recv_len;
    
    uint16_t calc_crc = calculate_crc(response, recv_len - 2);
    uint16_t recv_crc = (response[*resp_len - 1] << 8) | response[*resp_len - 2];
    
    if (calc_crc != recv_crc) {
        fprintf(stderr, "CRC校验不匹配: 计算值=0x%04X, 接收值=0x%04X\n", calc_crc, recv_crc);
        return -1;
    }
    
    return 0;
}

// 设置控制方式（0-手动 1-自动）
int set_control_mode(int sock, int mode) {
    if (mode != 0 && mode != 1) {
        fprintf(stderr, "无效的控制方式: %d（必须是0或1）\n", mode);
        return -1;
    }
    
    uint16_t mode_val = mode ? MODE_AUTO : MODE_MANUAL;
    uint8_t request[8] = {
        DEVICE_ADDR,
        SET_SINGLE_REG,
        (uint8_t)((CONTROL_MODE_ADDR >> 8) & 0xFF),  // 地址高字节
        (uint8_t)(CONTROL_MODE_ADDR & 0xFF),         // 地址低字节
        (uint8_t)((mode_val >> 8) & 0xFF),           // 定值高字节
        (uint8_t)(mode_val & 0xFF),                  // 定值低字节
        0x00, 0x00                                   // CRC占位
    };

    // 计算CRC
    uint16_t crc = calculate_crc(request, 6);
    request[6] = (uint8_t)(crc & 0xFF);
    request[7] = (uint8_t)((crc >> 8) & 0xFF);

    uint8_t response[256];
    size_t resp_len;
    
    if (modbus_transaction(sock, request, 8, response, &resp_len) != 0) {
        printf("设置控制方式失败\n");
        return -1;
    }
    
    control_mode = mode;
    printf("控制方式已设置为: %s\n", mode ? "自动" : "手动");
    return 0;
}

// 读取灯状态
int read_lamps_status(int sock, uint8_t *lamp_status) {
    uint8_t request[8] = {
        DEVICE_ADDR,
        READ_DI,                 
        (uint8_t)((LAMPS_START_ADDR >> 8) & 0xFF),
        (uint8_t)(LAMPS_START_ADDR & 0xFF),
        0x00,
        TOTAL_LAMPS,             
        0x00, 0x00
    };

    uint16_t crc = calculate_crc(request, 6);
    request[6] = (uint8_t)(crc & 0xFF);
    request[7] = (uint8_t)((crc >> 8) & 0xFF);

    uint8_t response[256];
    size_t resp_len;
    
    if (modbus_transaction(sock, request, 8, response, &resp_len) != 0) {
        return -1;
    }

    if (response[1] != READ_DI || response[2] != (TOTAL_LAMPS + 7) / 8) {
        fprintf(stderr, "灯状态响应格式无效\n");
        return -1;
    }
    
    *lamp_status = response[3];
    for (int i = 0; i < TOTAL_LAMPS; i++) {
        lamp_states[i] = (*lamp_status & (1 << i)) ? 1 : 0;
    }
    
    return 0;
}

// 控制单个灯
int control_lamp(int sock, int index, int state) {
    if (index < 0 || index >= TOTAL_LAMPS) {
        fprintf(stderr, "无效的灯索引: %d\n", index);
        return -1;
    }
    
    uint16_t command = state ? ON_COMMAND : OFF_COMMAND;
    uint16_t lamp_addr = LAMPS_START_ADDR + index;
    
    uint8_t request[8] = {
        DEVICE_ADDR,
        CONTROL_DO,
        (uint8_t)((lamp_addr >> 8) & 0xFF),
        (uint8_t)(lamp_addr & 0xFF),
        (uint8_t)((command >> 8) & 0xFF),
        (uint8_t)(command & 0xFF),
        0x00, 0x00
    };

    uint16_t crc = calculate_crc(request, 6);
    request[6] = (uint8_t)(crc & 0xFF);
    request[7] = (uint8_t)((crc >> 8) & 0xFF);

    uint8_t response[256];
    size_t resp_len;
    
    if (modbus_transaction(sock, request, 8, response, &resp_len) != 0) {
        return -1;
    }
    
    lamp_states[index] = state;
    return 0;
}

// 控制传送带
int control_conveyor(int sock, int state) {
    uint16_t command = state ? ON_COMMAND : OFF_COMMAND;
    
    uint8_t request[8] = {
        DEVICE_ADDR,
        CONTROL_DO,
        (uint8_t)((CONVEYOR_ADDR >> 8) & 0xFF),
        (uint8_t)(CONVEYOR_ADDR & 0xFF),
        (uint8_t)((command >> 8) & 0xFF),
        (uint8_t)(command & 0xFF),
        0x00, 0x00
    };

    uint16_t crc = calculate_crc(request, 6);
    request[6] = (uint8_t)(crc & 0xFF);
    request[7] = (uint8_t)((crc >> 8) & 0xFF);

    uint8_t response[256];
    size_t resp_len;
    
    if (modbus_transaction(sock, request, 8, response, &resp_len) != 0) {
        return -1;
    }
    
    conveyor_state = state;
    return 0;
}

// 控制机械臂
int control_robot_arm(int sock, int state) {
    uint16_t command = state ? ON_COMMAND : OFF_COMMAND;
    
    uint8_t request[8] = {
        DEVICE_ADDR,
        CONTROL_DO,
        (uint8_t)((ROBOT_ARM_ADDR >> 8) & 0xFF),
        (uint8_t)(ROBOT_ARM_ADDR & 0xFF),
        (uint8_t)((command >> 8) & 0xFF),
        (uint8_t)(command & 0xFF),
        0x00, 0x00
    };

    uint16_t crc = calculate_crc(request, 6);
    request[6] = (uint8_t)(crc & 0xFF);
    request[7] = (uint8_t)((crc >> 8) & 0xFF);

    uint8_t response[256];
    size_t resp_len;
    
    if (modbus_transaction(sock, request, 8, response, &resp_len) != 0) {
        return -1;
    }
    
    robot_arm_state = state;
    return 0;
}