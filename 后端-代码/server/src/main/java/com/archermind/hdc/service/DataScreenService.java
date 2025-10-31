package com.archermind.hdc.service;


import com.alibaba.fastjson.JSONObject;
import com.archermind.hdc.dto.DataScreenResponseDto;
import com.archermind.hdc.dto.MachineFailureDto;
import com.archermind.hdc.dto.MachineRuntimeDto;
import com.archermind.hdc.entity.Group;
import com.archermind.hdc.entity.GroupVisitor;
import com.archermind.hdc.mapper.GroupMapper;
import com.archermind.hdc.mapper.GroupVisitorMapper;
import com.archermind.hdc.service.ws.DataScreenWebSocketService;
import com.baomidou.mybatisplus.core.conditions.query.QueryWrapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.Duration;
import java.time.LocalDateTime;
import java.util.HashMap;
import java.util.Iterator;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.stream.Collectors;

@Service
public class DataScreenService {

    private Map<Long,LocalDateTime> defaultBeginTimeMap = new HashMap<Long,LocalDateTime>();

    // 外层key为groupId，内层key有两个，一个runTime（运行时长），一个waitTime（待机时长）
    private Map<Long, MachineRuntimeDto> runTimeMap = new HashMap<>();
    private Map<Long, JSONObject> runTimeJOMap = new HashMap<>();

    @Autowired
    private GroupVisitorMapper groupVisitorMapper;

    @Autowired
    private MachineFailureService machineFailureService;

    @Autowired
    private AdapterPlcService adapterPlcService;

    @Autowired
    private GroupMapper groupMapper;

    @Autowired
    private ProductStoreService productStoreService;

    @Autowired
    private ProductionService productionService;

    @Autowired
    private EnergyLabelService energyLabelService;

    @Autowired
    private ProductService productService;



    // 发送全部数据到数据大屏
    public void pushAllData2Screen(Long groupId){

        Group group = groupMapper.selectById(groupId);
        if (group == null){
            DataScreenWebSocketService.sentMessageByGroupId(groupId,"展会分组不存在，请断开后重试");
            return;
        }

        //访客数据
        pushVisitorData2Screen(groupId);

        // 设备数据
        pushMachineData2Screen(groupId);

        // 产品数据
        pushProductData2Screen(groupId);

    }

    public void pushVisitorData2Screen(Long groupId){
        DataScreenWebSocketService.sentMessageByGroupId(groupId,getVisitorDateStr(groupId));
    }

    public void pushMachineData2Screen(Long groupId){
        DataScreenWebSocketService.sentMessageByGroupId(groupId, getMachineDateStr(groupId));
    }

    public void pushProductData2Screen(Long groupId){
        DataScreenWebSocketService.sentMessageByGroupId(groupId,getProductDateStr(groupId));
    }

    private String getProductDateStr(Long groupId) {
        // 今日出入库（保持不变）
        JSONObject store4Today = productStoreService.getProductStoreInfo4Today(groupId);
        // 年度产量总览（保持不变）
        Map<String, JSONObject> productionInfoMap = productionService.productionByYear(groupId);

        // 重点调整：重构 productionByTypeAndModel 结构
        JSONObject originalProduction = productionInfoMap.get("productionByTypeAndModel");
        JSONObject newProductionByTypeAndModel = new JSONObject();
        // 创建 T9527 顶级节点
        JSONObject t9527Node = new JSONObject();
        newProductionByTypeAndModel.put("T9527", t9527Node);

        // 如果原始数据存在，提取各型号数据到 T9527 节点下
        if (originalProduction != null) {
            // 定义需要保留的产品型号
            String[] models = {"X50", "X50-PRO", "X60", "X60-PRO"};
            for (String model : models) {
                if (originalProduction.containsKey(model)) {
                    JSONObject modelNode = originalProduction.getJSONObject(model);
                    // 提取该型号下的 T9527 数据
                    if (modelNode.containsKey("T9527")) {
                        t9527Node.put(model, modelNode.getJSONObject("T9527"));
                    } else {
                        // 如果原始数据中没有 T9527，设置为默认值
                        JSONObject defaultData = new JSONObject();
                        defaultData.put("actual", 0);
                        defaultData.put("rate", 0);
                        defaultData.put("planned", 0);
                        t9527Node.put(model, defaultData);
                    }
                } else {
                    // 如果原始数据中没有该型号，设置为默认值
                    JSONObject defaultData = new JSONObject();
                    defaultData.put("actual", 0);
                    defaultData.put("rate", 0);
                    defaultData.put("planned", 0);
                    t9527Node.put(model, defaultData);
                }
            }
        }

        JSONObject result = new JSONObject();
        result.put("store4Today", store4Today); // 今日出入库（保持不变）
        result.put("productionByMonth", productionInfoMap.get("productionByMonth")); // 年度产量总览（保持不变）
        result.put("productionByTypeAndModel", newProductionByTypeAndModel); // 重构后的产品产量统计
        result.put("energyLabelStats", energyLabelService.getEnergyLabelStats(groupId)); // 能效标签统计（保持不变）

        DataScreenResponseDto responseDto = new DataScreenResponseDto();
        responseDto.setGroupId(groupId);
        responseDto.setType(DataScreenResponseDto.Type.PRODUCT.name().toLowerCase());
        responseDto.setData(result);

        return JSONObject.toJSONString(responseDto);
    }

    // 专门处理 productionByTypeAndModel 的筛选逻辑
    private void filterProductionByTypeAndModel(JSONObject typeAndModelJson) {
        // 迭代外层键（如X50、pad、X60等）
        Iterator<String> outerKeys = typeAndModelJson.keySet().iterator();
        while (outerKeys.hasNext()) {
            String outerKey = outerKeys.next();
            Object outerValue = typeAndModelJson.get(outerKey);

            // 如果外层值是JSONObject（嵌套结构）
            if (outerValue instanceof JSONObject) {
                JSONObject innerJson = (JSONObject) outerValue;
                Iterator<String> innerKeys = innerJson.keySet().iterator();

                // 标记当前外层是否还有有效数据
                boolean hasValidInner = false;

                // 迭代内层键（如T5927、T9527、pad20250806等）
                while (innerKeys.hasNext()) {
                    String innerKey = innerKeys.next();
                    // 只保留内层键为T9527的数据
                    if (!"T9527".equals(innerKey)) {
                        innerKeys.remove(); // 移除非T9527的内层数据
                    } else {
                        hasValidInner = true; // 标记存在有效数据
                    }
                }

                // 如果外层对象下已没有有效内层数据，移除整个外层键
                if (!hasValidInner) {
                    outerKeys.remove();
                }
            } else {
                // 如果外层值不是JSONObject，直接移除（非目标结构）
                outerKeys.remove();
            }
        }
    }

    private String getMachineDateStr(Long groupId) {
        // 1. 获取设备故障和状态
        Map<String, List<MachineFailureDto>> failureMap = machineFailureService.mapByEquipmentName(groupId);
        List<Integer> switches = adapterPlcService.getSwitches(groupId); // [1,0,1,0]
        List<Integer> lamps = adapterPlcService.getLamps(groupId);
        // 2. 初始化四台机床数据
        LocalDateTime now = LocalDateTime.now();
        LocalDateTime defaultBeginTime = getDefaultBeginTime(groupId);

        // 3. 构建每台机床数据
        JSONObject machineInfo = new JSONObject();
        for (int i = 0; i < 4; i++) {
            int machineNum = i + 1; // 机床编号1-4
            MachineRuntimeDto dto = getOrCreateMachineDto(
                    groupId,
                    machineNum,
                    switches.get(i),
                    now,
                    defaultBeginTime
            );

            JSONObject machineData = new JSONObject();
            machineData.put("runTime", dto.getRuntimeStr());
            machineData.put("waitTime", dto.getWaitTimeStr());
            machineData.put("operator", dto.getOperator());
            machineData.put("efficiency", dto.getEfficiency());
            machineData.put("qualityRate", dto.getQualityRate());

            machineInfo.put("jichuang" + machineNum, machineData);
        }

        // 4. 构建返回JSON（保持原结构）
        JSONObject root = new JSONObject();
        root.put("failureMap", failureMap);
        root.put("switches", switches);
        root.put("lamps", lamps);
        root.put("machineInfo", machineInfo);

        DataScreenResponseDto responseDto = new DataScreenResponseDto();
        responseDto.setGroupId(groupId);
        responseDto.setType(DataScreenResponseDto.Type.EQUIPMENT.name().toLowerCase());
        responseDto.setData(root);

        return JSONObject.toJSONString(responseDto);
    }

    // 辅助方法：处理单台机床数据
    private MachineRuntimeDto getOrCreateMachineDto(
            Long groupId, int machineNum, int currentState,
            LocalDateTime now, LocalDateTime defaultBeginTime
    ) {
        Long cacheKey = groupId * 10L + machineNum;
        MachineRuntimeDto dto = runTimeMap.computeIfAbsent(
                cacheKey,
                k -> new MachineRuntimeDto(machineNum)
        );

        // 计算该机床的独立运行时
        if (dto.getLastStateTime() != null) {
            Duration duration = Duration.between(dto.getLastStateTime(), now);
            if (dto.getLastState() == 1) {
                dto.setRuntime(addDuration(dto.getRuntime(), duration));
            } else {
                dto.setWaitTime(addDuration(dto.getWaitTime(), duration));
            }
        } else {
            Duration initialDuration = Duration.between(defaultBeginTime, now);
            if (currentState == 1) dto.setRuntime(initialDuration);
            else dto.setWaitTime(initialDuration);
        }

        dto.setLastState(currentState);
        dto.setLastStateTime(now);
        return dto;
    }

    private Duration addDuration(Duration existing, Duration toAdd) {
        return existing != null ? existing.plus(toAdd) : toAdd;
    }
    // 辅助方法：获取默认起始时间
    private LocalDateTime getDefaultBeginTime(Long groupId) {
        return defaultBeginTimeMap.computeIfAbsent(groupId, k -> {
            Group group = groupMapper.selectById(groupId);
            return group.getMachineBaseTime() != null ?
                    group.getMachineBaseTime() : group.getBeginTime();
        });
    }


    private String getVisitorDateStr(Long groupId){
        QueryWrapper<GroupVisitor> queryWrapper = new QueryWrapper<>();
        queryWrapper.lambda().eq(GroupVisitor::getGroupId,groupId);
        List<GroupVisitor> list = groupVisitorMapper.selectList(queryWrapper);
        // 今天的数据
        List<GroupVisitor> todayList = list.stream().filter(item -> item.getCreateTime().toLocalDate().equals(LocalDateTime.now().toLocalDate())).collect(Collectors.toList());
        long todayVisitorCount = todayList.stream().filter(item -> "visitor".equalsIgnoreCase(item.getType())).mapToInt(GroupVisitor::getCount).reduce(0,Integer::sum);
        long todayEmployeeCount = todayList.stream().filter(item -> "employee".equalsIgnoreCase(item.getType())).mapToInt(GroupVisitor::getCount).reduce(0,Integer::sum);
        JSONObject today = new JSONObject();
        today.put("visitor",todayVisitorCount);
        today.put("employee",todayEmployeeCount);
        //今年的数据
        List<GroupVisitor> theYearList = list.stream().filter(item -> item.getCreateTime().getYear()==LocalDateTime.now().getYear()).collect(Collectors.toList());
        long theYearVisitorCount = theYearList.stream().filter(item -> "visitor".equalsIgnoreCase(item.getType())).mapToInt(GroupVisitor::getCount).reduce(0,Integer::sum);
        long theYearEmployeeCount = theYearList.stream().filter(item -> "employee".equalsIgnoreCase(item.getType())).mapToInt(GroupVisitor::getCount).reduce(0,Integer::sum);
        JSONObject thisYear = new JSONObject();
        thisYear.put("visitor",theYearVisitorCount);
        thisYear.put("employee",theYearEmployeeCount);
        //最近3小时
        long count4Last3Hours = list.stream().filter(item -> item.getCreateTime().isAfter(LocalDateTime.now().minusHours(3))).mapToInt(GroupVisitor::getCount).reduce(0,Integer::sum);
        DataScreenResponseDto visitorDto = new DataScreenResponseDto();
        visitorDto.setGroupId(groupId);
        visitorDto.setType(DataScreenResponseDto.Type.VISITOR.name().toLowerCase());
        JSONObject root = new JSONObject();
        root.put("today",today);
        root.put("thisYear",thisYear);
        root.put("last3Hours",count4Last3Hours);
        visitorDto.setData(root);

        return JSONObject.toJSONString(visitorDto);
    }

}