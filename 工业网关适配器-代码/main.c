#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <pthread.h>
#include <MQTTClient.h>

// 全局变量定义
int plc_sock = -1;
MQTTClient mqttClient;
pthread_mutex_t plc_mutex = PTHREAD_MUTEX_INITIALIZER;
int running = 1;

// 设备状态
int robot_arm_state = 0;    // index 0
int conveyor_state = 0;     // index 1
int lamp_states[TOTAL_LAMPS] = {0};  // 灯状态（0-2对应DO3-5）
int control_mode = 0;       // 0-手动 1-自动

// 外部函数声明
extern int connect_to_plc();
extern int set_control_mode(int sock, int mode);
extern void publish_online_status();
extern void request_group_devices();
extern void subscribe_group_topic();

// 信号处理函数
void handle_signal(int sig) {
    running = 0;
    printf("\n收到退出信号，正在清理资源...\n");
}

int main(int argc, char* argv[]) {
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    
    // 初始化PLC连接
    plc_sock = connect_to_plc();
    if (plc_sock < 0) {
        fprintf(stderr, "无法连接到PLC，程序退出\n");
        return 1;
    }
    
    // 初始化MQTT客户端
    int rc;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    
    if ((rc = MQTTClient_create(&mqttClient, MQTT_ADDRESS, MQTT_CLIENTID,
        MQTTCLIENT_PERSISTENCE_NONE, NULL)) != MQTTCLIENT_SUCCESS) {
        fprintf(stderr, "无法创建MQTT客户端，返回代码 %d\n", rc);
        close(plc_sock);
        return 1;
    }
    
    // 设置MQTT回调函数
    MQTTClient_setCallbacks(mqttClient, NULL, connlost, msgarrvd, deliveryComplete);
    
    // 连接MQTT服务器
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    if ((rc = MQTTClient_connect(mqttClient, &conn_opts)) != MQTTCLIENT_SUCCESS) {
        fprintf(stderr, "无法连接到MQTT服务器，返回代码 %d\n", rc);
        MQTTClient_destroy(&mqttClient);
        close(plc_sock);
        return 1;
    }
    printf("✅ 成功连接到MQTT服务器: %s\n", MQTT_ADDRESS);
    
    // 订阅所有主题
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_CTRL, MQTT_QOS);
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADAUTO, MQTT_QOS);
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADMANUAL, MQTT_QOS);
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_SYNC_CMD, MQTT_QOS);
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_ONLINE_CMD, MQTT_QOS);
    MQTTClient_subscribe(mqttClient, MQTT_TOPIC_PADACTION, MQTT_QOS);
    subscribe_group_topic();
    
    // 初始化控制方式为手动
    set_control_mode(plc_sock, 0);
    
    // 发布初始在线状态
    publish_online_status();
    
    // 请求分组设备
    request_group_devices();
   
    // 主循环
    printf("PLC控制器启动完成，等待指令...\n");
    while (running) {
        sleep(1);
    }
    
    // 清理资源
    MQTTClient_disconnect(mqttClient, 1000);
    MQTTClient_destroy(&mqttClient);
    if (plc_sock >= 0) {
        close(plc_sock);
    }
    pthread_mutex_destroy(&plc_mutex);
    
    printf("资源清理完成，程序退出\n");
    return 0;
}