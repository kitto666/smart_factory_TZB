package com.archermind.hdc.service;

import com.alibaba.fastjson.JSONObject;
import com.archermind.hdc.mapper.ProductMapper;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import com.archermind.hdc.service.EnergyLabelService;

import java.util.List;
import java.util.Map;

public interface EnergyLabelService {
    JSONObject getEnergyLabelStats(Long groupId);
}
