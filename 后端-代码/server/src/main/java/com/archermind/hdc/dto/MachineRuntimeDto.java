package com.archermind.hdc.dto;

import lombok.Data;

import java.time.Duration;
import java.time.LocalDateTime;
import java.time.LocalTime;
import java.time.format.DateTimeFormatter;
import java.util.HashMap;
import java.util.Map;
import java.util.concurrent.TimeUnit;

@Data
public class MachineRuntimeDto {

    // 运行时数据（动态计算）
    private Duration runtime;
    private String runtimeStr = "00:00:00";
    private Duration waitTime;
    private String waitTimeStr = "00:00:00";
    private int lastState = 0;
    private LocalDateTime lastStateTime;

    // 按机床型号硬编码的静态数据（1-4号机床）
    private static final Map<Integer, String> OPERATORS = new HashMap<Integer, String>() {{
        put(1, "张小明");
        put(2, "王浩");
        put(3, "李娜");
        put(4, "赵强");
    }};

    private static final Map<Integer, String> EFFICIENCIES = new HashMap<Integer, String>() {{
        put(1, "78%");
        put(2, "85%");
        put(3, "90%");
        put(4, "82%");
    }};

    private static final Map<Integer, String> QUALITY_RATES = new HashMap<Integer, String>() {{
        put(1, "89%");
        put(2, "95%");
        put(3, "97%");
        put(4, "91%");
    }};

    // 动态绑定机床型号
    private int machineNumber; // 新增字段：机床编号（1-4）

    // 构造时绑定机床编号
    public MachineRuntimeDto(int machineNumber) {
        this.machineNumber = machineNumber;
    }

    // 获取当前机床的硬编码数据
    public String getOperator() {
        return OPERATORS.get(machineNumber);
    }
    public String getEfficiency() {
        return EFFICIENCIES.get(machineNumber);
    }
    public String getQualityRate() {
        return QUALITY_RATES.get(machineNumber);
    }

//    DateTimeFormatter formatter = DateTimeFormatter.ofPattern("HH:mm:ss");

    public void setRuntime(Duration runtime){
        if (runtime == null){
            return;
        }
        this.runtime = runtime;
        long hours = TimeUnit.MILLISECONDS.toHours(runtime.toMillis());
        long minutes = TimeUnit.MILLISECONDS.toMinutes(runtime.toMillis()) %60;
        long millis = TimeUnit.MILLISECONDS.toSeconds(runtime.toMillis()) %60;
        this.runtimeStr=String.format("%02d:%02d:%02d",hours,minutes,millis);
    }

    public void setWaitTime(Duration waitTime){
        if (waitTime == null){
            return;
        }
        this.waitTime = waitTime;
        long hours = TimeUnit.MILLISECONDS.toHours(waitTime.toMillis());
        long minutes = TimeUnit.MILLISECONDS.toMinutes(waitTime.toMillis()) %60;
        long millis = TimeUnit.MILLISECONDS.toSeconds(waitTime.toMillis()) %60;
        this.waitTimeStr=String.format("%02d:%02d:%02d",hours,minutes,millis);

    }
}
