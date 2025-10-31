#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <MQTTClient.h>
#include <pthread.h>

// 设备常量定义
#define DEVICE_SN     "adapter"    // 设备SN
#define TOTAL_LAMPS   3        // 灯数量（DO3、4、5共3个）

// MQTT配置
#define MQTT_ADDRESS      "tcp://192.168.1.9:1883"
#define MQTT_CLIENTID     "adapter"
#define MQTT_TOPIC_CTRL   "order/adapter/action"       // 服务端控制指令
#define MQTT_TOPIC_STAT   "device/network/online"      // 终端在线状态
#define MQTT_TOPIC_SYNC   "order/service/sync"         // 全量状态上报
#define MQTT_TOPIC_SWITCH "order/service/switch"       // 机械臂/传送带状态
#define MQTT_TOPIC_LAMPS  "order/service/lamps"        // 灯状态上报
#define MQTT_TOPIC_GROUP_REQ "softbus/request/groupconn" // 分组设备请求
#define MQTT_TOPIC_SYNC_CMD "order/adapter/sync"       // 全量同步指令
#define MQTT_TOPIC_ONLINE_CMD "sync/online"            // 在线状态指令
#define MQTT_TOPIC_GROUP_RESP "softbus/groupconn/%s"   // 分组响应
#define MQTT_TOPIC_PADAUTO   "order/adapter/padauto"    // 自动搬运
#define MQTT_TOPIC_PADMANUAL "order/adapter/padmanual"  // 手动控制
#define MQTT_TOPIC_PADACTION "order/adapter/padaction"  // 灯控制主题
#define MQTT_QOS         1       // QoS等级
#define MQTT_TIMEOUT     10000L

// 全局变量声明（在主模块中定义）
extern int plc_sock;
extern MQTTClient mqttClient;
extern int robot_arm_state;
extern int conveyor_state;
extern int lamp_states[TOTAL_LAMPS];
extern int control_mode;
extern int running;
extern pthread_mutex_t plc_mutex;

// 外部函数声明（Modbus部分）
extern int set_control_mode(int sock, int mode);
extern int read_lamps_status(int sock, uint8_t *lamp_status);
extern int control_lamp(int sock, int index, int state);
extern int control_conveyor(int sock, int state);
extern int control_robot_arm(int sock, int state);
extern uint16_t calculate_crc(uint8_t *data, size_t length);

// 字符串解析工具函数
static const char* skip_whitespace(const char* str) {
    while (*str && (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r')) {
        str++;
    }
    return str;
}

// 从JSON中提取整数
int extract_int_from_json(const char *json, const char *key, int *value) {
    if (!json || !key || !value) return -1;
    
    char key_pattern[128];
    snprintf(key_pattern, sizeof(key_pattern), "\"%s\"", key);
    
    const char* key_pos = strstr(json, key_pattern);
    if (!key_pos) {
        printf("未找到键: %s\n", key);
        return -1;
    }
    key_pos += strlen(key_pattern);
    
    key_pos = skip_whitespace(key_pos);
    if (*key_pos != ':') {
        printf("键%s后缺少冒号\n", key);
        return -1;
    }
    key_pos++;
    key_pos = skip_whitespace(key_pos);
    
    char* endptr;
    long num = strtol(key_pos, &endptr, 10);
    if (endptr == key_pos) {
        printf("键%s的值不是整数\n", key);
        return -1;
    }
    
    *value = (int)num;
    return 0;
}

// 从JSON中提取字符串
int extract_str_from_json(const char *json, const char *key, char *value, size_t len) {
    if (!json || !key || !value || len == 0) return -1;
    
    char key_pattern[128];
    snprintf(key_pattern, sizeof(key_pattern), "\"%s\"", key);
    
    const char* key_pos = strstr(json, key_pattern);
    if (!key_pos) {
        printf("未找到键: %s\n", key);
        return -1;
    }
    key_pos += strlen(key_pattern);
    
    key_pos = skip_whitespace(key_pos);
    if (*key_pos != ':') {
        printf("键%s后缺少冒号\n", key);
        return -1;
    }
    key_pos++;
    key_pos = skip_whitespace(key_pos);
    
    if (*key_pos != '"') {
        printf("键%s的值不是字符串\n", key);
        return -1;
    }
    key_pos++;
    
    const char* end_quote = strchr(key_pos, '"');
    if (!end_quote) {
        printf("键%s的字符串缺少结束引号\n", key);
        return -1;
    }
    
    size_t str_len = end_quote - key_pos;
    if (str_len >= len) {
        printf("键%s的值过长\n", key);
        return -1;
    }
    strncpy(value, key_pos, str_len);
    value[str_len] = '\0';
    
    return 0;
}

// 发布在线状态
void publish_online_status() {
    char payload[100];
    snprintf(payload, sizeof(payload), "{\"sn\":\"%s\"}", DEVICE_SN);
         
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = MQTT_QOS;  
    pubmsg.retained = 0;
    
    MQTTClient_deliveryToken token;
    MQTTClient_publishMessage(mqttClient, MQTT_TOPIC_STAT, &pubmsg, &token);
}

// 发布PLC全量状态
void publish_plc_full_status(uint8_t lamp_status) {
    char payload[300];
    char lamps_str[50] = "[";  
    for (int i = 0; i < TOTAL_LAMPS; i++) {
        char temp[5];
        sprintf(temp, "%d", lamp_states[i]);  
        strcat(lamps_str, temp);
        if (i < TOTAL_LAMPS - 1) strcat(lamps_str, ",");
    }
    strcat(lamps_str, "]");
    
    snprintf(payload, sizeof(payload), 
             "{\"sn\":\"%s\","
             "\"device\":[%d,%d,0,0],"
             "\"totalLamps\":%d,"
             "\"lamps\":%s,"
             "\"version\":\"0.00\"}", 
             DEVICE_SN,
             robot_arm_state, conveyor_state,
             TOTAL_LAMPS,
             lamps_str);
             
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = MQTT_QOS;  
    pubmsg.retained = 0;
    
    MQTTClient_deliveryToken token;
    MQTTClient_publishMessage(mqttClient, MQTT_TOPIC_SYNC, &pubmsg, &token);
}

// 发布灯状态
void publish_lamp_status(int index, int action) {
    char payload[200];
    snprintf(payload, sizeof(payload), 
             "{\"sn\":\"%s\","
             "\"index\":%d,"
             "\"totalLamps\":%d,"
             "\"action\":\"%d\"}",
             DEVICE_SN,
             index,
             TOTAL_LAMPS,
             action);
             
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = MQTT_QOS;  
    pubmsg.retained = 0;
    
    MQTTClient_deliveryToken token;
    MQTTClient_publishMessage(mqttClient, MQTT_TOPIC_LAMPS, &pubmsg, &token);
}

// 发布开关状态（机械臂/传送带）
void publish_switch_status(int index, int action) {
    char payload[200];
    snprintf(payload, sizeof(payload), 
             "{\"sn\":\"%s\","
             "\"index\":%d,"
             "\"action\":%d}", 
             DEVICE_SN,
             index,
             action);
             
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = MQTT_QOS;  
    pubmsg.retained = 0;
    
    MQTTClient_deliveryToken token;
    MQTTClient_publishMessage(mqttClient, MQTT_TOPIC_SWITCH, &pubmsg, &token);
}

// 请求分组设备
void request_group_devices() {
    char payload[150];
    snprintf(payload, sizeof(payload), "{\"sn\":\"%s\"}", DEVICE_SN);
             
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = payload;
    pubmsg.payloadlen = strlen(payload);
    pubmsg.qos = MQTT_QOS;  
    pubmsg.retained = 0;
    
    MQTTClient_deliveryToken token;
    MQTTClient_publishMessage(mqttClient, MQTT_TOPIC_GROUP_REQ, &pubmsg, &token);
}

// 订阅分组主题
void subscribe_group_topic() {
    char group_topic[128];
    snprintf(group_topic, sizeof(group_topic), MQTT_TOPIC_GROUP_RESP, DEVICE_SN);
    MQTTClient_subscribe(mqttClient, group_topic, MQTT_QOS);  
}

// MQTT消息到达回调
int msgarrvd(void *context, char *topicName, int topicLen, MQTTClient_message *message) {
    char* payload = (char*)message->payload;
    pthread_mutex_lock(&plc_mutex);
    
    char expected_group_topic[128];
    snprintf(expected_group_topic, sizeof(expected_group_topic), MQTT_TOPIC_GROUP_RESP, DEVICE_SN);
    
    if (plc_sock >= 0) {
        // 处理在线状态指令（sync/online）
        if (strcmp(topicName, MQTT_TOPIC_ONLINE_CMD) == 0) {
            char syncId[128] = {0};
            if (extract_str_from_json(payload, "syncId", syncId, sizeof(syncId)) == 0) {
                publish_online_status();
            } else {
                printf("解析sync/online指令失败: %s\n", payload);
            }
        }
        // 处理全量同步指令（order/adapter/sync）
        else if (strcmp(topicName, MQTT_TOPIC_SYNC_CMD) == 0) {
            uint8_t lamp_status = 0;
            read_lamps_status(plc_sock, &lamp_status);
            publish_plc_full_status(lamp_status);
        }
        // 处理设备控制指令（order/adapter/action）
        else if (strcmp(topicName, MQTT_TOPIC_CTRL) == 0) {
            int index = -1;
            int action_val = -1;
            char sn[128] = {0};
            
            if (extract_str_from_json(payload, "sn", sn, sizeof(sn)) == 0 &&
                extract_int_from_json(payload, "index", &index) == 0 &&
                extract_int_from_json(payload, "action", &action_val) == 0) {
                
                if (index >= 0 && index < TOTAL_LAMPS) {
                    if (control_lamp(plc_sock, index, action_val) == 0) {
                        publish_lamp_status(index, action_val);
                    }
                } else if (index == 0 || index == 1) {
                    int success = 0;
                    switch(index) {
                        case 0: 
                            success = (control_robot_arm(plc_sock, action_val) == 0);
                            break;
                        case 1: 
                            success = (control_conveyor(plc_sock, action_val) == 0);
                            break;
                    }
                    if (success) {
                        publish_switch_status(index, action_val);
                    }
                }
            } else {
                printf("解析order/adapter/action指令失败: %s\n", payload);
            }
        }
        // 处理自动搬运指令（order/adapter/padauto）
        else if (strcmp(topicName, MQTT_TOPIC_PADAUTO) == 0) {
            int action = -1;
            
            if (extract_int_from_json(payload, "action", &action) == 0) {
                printf("收到自动搬运指令: action=%d\n", action);
                // 先设置为自动模式
                if (set_control_mode(plc_sock, 1) != 0) {
                    printf("自动模式设置失败\n");	
                }
                publish_switch_status(0, action);
                publish_switch_status(1, action);
                publish_lamp_status(0, action);
                publish_lamp_status(1, action);
                publish_lamp_status(2, action);
            }
        }
        // 处理手动控制指令（order/adapter/padmanual）
        else if (strcmp(topicName, MQTT_TOPIC_PADMANUAL) == 0) {
            int index = -1;
            int action = -1;
            
            if (extract_int_from_json(payload, "index", &index) == 0 &&
                extract_int_from_json(payload, "action", &action) == 0) {
                
                printf("收到手动控制指令: index=%d, action=%d\n", index, action);
                // 先设置为手动模式
                if (set_control_mode(plc_sock, 0) != 0) {
                    printf("手动模式设置失败，尝试继续执行控制指令...\n");
                }
                
                int success = 0;
                if ((index == 0 || index == 1) && (action == 0 || action == 1)) {
                    switch(index) {
                        case 0: 
                            success = (control_robot_arm(plc_sock, action) == 0);
                            break;
                        case 1: 
                            success = (control_conveyor(plc_sock, action) == 0);
                            break;
                    }
                    
                    if (success) {
                        publish_switch_status(index, action);
                    }
                }
            } else {
                printf("解析手动控制指令失败: %s\n", payload);
            }
        }
        // 处理灯控制主题（order/adapter/padaction）
        else if (strcmp(topicName, MQTT_TOPIC_PADACTION) == 0) {
            int index = -1;
            int action = -1;
            
            if (extract_int_from_json(payload, "index", &index) == 0 &&
                extract_int_from_json(payload, "action", &action) == 0) {
                
                printf("收到灯控制指令: index=%d, action=%d\n", index, action);
                // 先设置为手动模式
                if (set_control_mode(plc_sock, 0) != 0) {
                    printf("手动模式设置失败，尝试继续执行灯控制指令...\n");
                }
                
                if (index >= 0 && index < TOTAL_LAMPS && (action == 0 || action == 1)) {
                    if (control_lamp(plc_sock, index, action) == 0) {
                        publish_lamp_status(index, action);
                    }
                }
            } else {
                printf("解析灯控制指令失败: %s\n", payload);
            }
        }
        // 处理分组响应
        else if (strcmp(topicName, expected_group_topic) == 0) {
            printf("收到分组设备列表: %s\n", payload);
        }
    }
    
cleanup:
    pthread_mutex_unlock(&plc_mutex);
    MQTTClient_freeMessage(&message);
    MQTTClient_free(topicName);
    return 1;
}

// MQTT连接丢失处理
void connlost(void *context, char *cause) {
    printf("\nMQTT连接丢失，原因: %s\n", cause ? cause : "未知原因");
    printf("尝试重新连接...\n");
    
    int rc;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    
    while (running && (rc = MQTTClient_connect(mqttClient, &conn_opts)) != MQTTCLIENT_SUCCESS) {
        printf("重连失败，返回代码 %d，将在1秒后重试...\n", rc);
        sleep(1);
    }
    
    if (running) {
        printf("MQTT重新连接成功\n");
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_CTRL, MQTT_QOS);
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADAUTO, MQTT_QOS);
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADMANUAL, MQTT_QOS);
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_SYNC_CMD, MQTT_QOS);
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_ONLINE_CMD, MQTT_QOS);
        MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADACTION, MQTT_QOS);
        subscribe_group_topic();
        
        publish_online_status();
    }
}

// 消息发送完成回调
void deliveryComplete(void *context, MQTTClient_deliveryToken dt) {
    // 消息发送完成处理（空实现）
}