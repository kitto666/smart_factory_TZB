package com.archermind.hdc.dto;  // 使用现有dto包

import lombok.Data;

@Data
public class ProductProductionDTO {
    private String typeName;      // 产品类型名
    private String typeCode;      // 产品类型码
    private String modelCode;     // 产品型号码
    private Integer actualProduction; // 实际产量
}