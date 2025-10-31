package com.archermind.hdc.dto;

import lombok.Data;
import java.util.List;


public class OrderServiceSyncDto {
    private String sn;       // 设备编号
    private List<Integer> device; // 设备状态数组
    private List<Integer> lamps;  // DI灯状态数组
}
