import http from '@ohos.net.http'
import promptAction from '@ohos.promptAction'
import CityBean from '../bean/CityBean'
import HttpRequest from './HttpRequest'
import preferenceModel from './preferenceModel'
import wifiManager from '@ohos.wifiManager'
import GroupBean from '../bean/GroupBean'

let macs: string[]
try {
  macs = wifiManager.getDeviceMacAddress()
  console.info("zhu--macs--" + JSON.stringify(macs))
}
catch (e) {
  console.error("zhu--get macs fail" + JSON.stringify(e))
}

class cityOption {
  value: string

  constructor(value: string) {
    this.value = value
  }
}
class Header {
  public contentType: string;

  constructor(contentType: string) {
    this.contentType = contentType;
  }
}
class GetCityInfo {
  cityListOption: cityOption[] = []

  async getAllCity(): Promise<CityBean[]> {
    let option = {
      method: http.RequestMethod.GET,
      connectTimeout: 10000,
      readTimeout: 10000,
      header: new Header('application/json'),
    }
    let res = await HttpRequest.request("hdc/api/city/listCity", option)
    console.info("zhu---res--" + JSON.stringify(res.result.data))
    if (res.code === http.ResponseCode.OK) {
      console.info("zhu--ResponseCode-" + JSON.stringify(res))
      if (res.result.code === 0) {
        new CityBean(res.code, res.result.data)
        let cityList: CityBean[] = []
        res.result.data.forEach(el => {
          cityList.push(new CityBean(el.id, el.name))
        })
        return cityList
      }
    } else {
      promptAction.showToast({
        message: '获取数据失败',
        duration: 2000
      });
      return
    }
  }

  async getCityDistrict(cityId): Promise<CityBean[]> {
    let option = {
      method: http.RequestMethod.GET,
      connectTimeout: 10000,
      readTimeout: 10000,
      header: new Header('application/json'),
    }
    console.info("zhu--cityId--" + JSON.stringify(option))
    let district = await HttpRequest.request("hdc/api/group/listGroup?cityId=" + cityId, option)
    if (district.code === http.ResponseCode.OK) {
      console.info("zhu--ResponseCode-" + JSON.stringify(district))
      let districtList: CityBean[] = []
      district.result.data.forEach(el => {
        districtList.push(new CityBean(el.id, el.name))
      })
      return districtList
    } else {
      promptAction.showToast({
        message: '获取数据失败',
        duration: 2000
      });
    }
  }

  async addJoinGroup(id) {
    let option = {
      method: http.RequestMethod.POST,
      connectTimeout: 10000,
      readTimeout: 10000,
      header: new Header('application/json'),
      extraData: {
        "groupId": id,
        "sn": macs,
        "type": "pad"
      }
    }
    console.info("zhu--id--" + JSON.stringify(option.extraData))
    let group = await HttpRequest.request("hdc/api/device/joinGroup", option)
    console.info("zhu--group--" + JSON.stringify(group))
    if (group.code === http.ResponseCode.OK) {
      if (group.result.code === 0) {
        await preferenceModel.putPreference("isGroup", "true")
      } else if (group.result.code === 1) {
        this.showToast(group.result.message)
      } else {
        this.showToast(group.result.message)
      }
    }
  }

  async isAddGroupHandler(): Promise<GroupBean> {
    let option = {
      method: http.RequestMethod.GET,
      connectTimeout: 10000,
      readTimeout: 10000,
      header: new Header('application/json'),
    }
    let group = await HttpRequest.request("hdc/api/device/whichGroup?deviceSn=" + macs, option)
    console.info("zhu--isAddGroupHandler--" + JSON.stringify(group))
    if (group.code === http.ResponseCode.OK) {
      if (group.result.data !== null) {
        let Group = new GroupBean()
        Group = {
          isAddGroup: group.result.success,
          cityId: group.result.data.cityId,
          cityName: group.result.data.cityName,
          districtId: group.result.data.id,
          districtName: group.result.data.name
        }
        return Group
      } else {
        return new GroupBean()
      }
    } else {
      this.showToast("请求数据失败")
      return new GroupBean()
    }
  }

  private showToast(msg: string, duration: number = 1500) {
    promptAction.showToast({
      message: msg,
      duration: duration
    })
  }
}

export default new GetCityInfo()