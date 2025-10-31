package com.archermind.hdc.service;

import com.alibaba.fastjson.JSONObject;
import com.archermind.hdc.mapper.ProductMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.util.List;
import java.util.Map;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;
import org.springframework.transaction.annotation.Transactional;

@Service
public class EnergyLabelServiceImpl implements EnergyLabelService {

    private static final Logger logger = LoggerFactory.getLogger(EnergyLabelServiceImpl.class);

    @Autowired
    private ProductMapper productMapper;

    @Override
    @Transactional
    public JSONObject getEnergyLabelStats(Long groupId) {
        // 1. 获取数据
        List<Map<String, Object>> productsWithLabels = productMapper.selectProductsWithEnergyLabel(groupId);

        // 2. 初始化计数器
        int label1Count = 0;
        int label2Count = 0;
        int label3Count = 0;
        int total = 0;

        // 3. 统计各能效标签数量
        for (Map<String, Object> product : productsWithLabels) {
            try {
                Integer label = (product.get("energy_label") != null)
                        ? Integer.parseInt(product.get("energy_label").toString())
                        : null;

                if (label == null) continue;

                switch (label) {
                    case 1: label1Count++; break;
                    case 2: label2Count++; break;
                    case 3: label3Count++; break;
                    default:
                        logger.warn("Unexpected energy label value: {}", label);
                }
                total++;
            } catch (Exception e) {
                logger.error("Error processing product energy label", e);
            }
        }

        // 4. 构建结果
        JSONObject result = new JSONObject();
        result.put("level1", label1Count);
        result.put("level2", label2Count);
        result.put("level3", label3Count);

        return result;
    }
}