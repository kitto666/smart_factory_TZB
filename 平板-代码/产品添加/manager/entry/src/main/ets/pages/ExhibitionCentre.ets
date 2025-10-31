import router from '@ohos.router'
import CityBean from '../bean/CityBean'
import GroupBean from '../bean/GroupBean'
import { ShouldRefreshList } from '../bean/ShouldRefreshList'
import GetCityInfo from '../model/GetCityInfo'

let TIME_ONE:number
let TIME_TWO:number

@Entry
@Component
struct ExhibitionCentre {
  @StorageLink("cityArea") cityArea: string = ""
  @StorageLink("cityList") cityList: CityBean[] = []
  @StorageLink("districtList") districtList: CityBean[] = []
  @StorageLink("districtId") districtId: number = -1
  @State cityIndex: number = -1
  @State cityText: string = ""
  @State cityListOption: SelectOption[] = []
  @State districtText: string = ""
  @State districtIndex: number = -1
  @State districtListOption: Array<SelectOption> = []
  @StorageLink("currentDistrict") currentDistrict: GroupBean = new GroupBean()

  async aboutToAppear() {
    console.info("zhu--currentDistrict--"+JSON.stringify(this.currentDistrict))
    this.cityText = this.currentDistrict.cityName
    this.districtText = this.currentDistrict.districtName
    this.cityList = await GetCityInfo.getAllCity()

    this.cityList.forEach((el, i) => {
      if (el.id === this.currentDistrict.cityId) { //根据城市id.获取index
        this.cityIndex = i
      }
      this.cityListOption.push({
        value: el.name
      })
    })
    this.districtList = await GetCityInfo.getCityDistrict(this.currentDistrict.cityId)
    this.districtList.forEach((el, i) => {
      if (el.id === this.currentDistrict.districtId) { //根据展区id.获取index
        this.districtIndex = i
      }
      this.districtListOption.push({
        value: el.name
      })
    })
  }

  build() {
    Column() {
      Column() {
        Text("选择设备所在展区")
          .CommonTextAttr(25, 400, "#000", 10, 1)
          .width("100%")
          .margin({ bottom: 10 })
          .textAlign(TextAlign.Center)
        Row() {
          Text("选择地区")
            .CommonTextAttr(20, 400, "#000", 10, 1)
          Select(this.cityListOption)
            .border({
              width: 1, color: "#000000"
            })
            .enabled(this.cityList.length !== 0)
            .width(150)
            .selected(this.cityIndex)
            .value(this.cityText)
            .font({ size: 16, weight: 500 })
            .fontColor('#182431')
            .selectedOptionFont({ size: 16, weight: 400 })
            .optionFont({ size: 16, weight: 400 })
            .onSelect(async (index: number, text?: string | undefined) => {
              clearTimeout(TIME_ONE)
              TIME_ONE = setTimeout(async () => {
                this.cityIndex = index;
                this.districtListOption = []
                if (text) {
                  this.cityText = text;
                  this.districtList = await GetCityInfo.getCityDistrict(this.cityList[this.cityIndex].id)
                  this.districtList.forEach(el => {
                    this.districtListOption.push({
                      value: el.name
                    })
                  })
                  this.districtText = this.districtList[0].name
                  this.districtIndex = 0
                  console.info("zhu--this.districtList-" + JSON.stringify(this.districtList))
                }
              }, 20)
            })
        }.width("50%")
        .margin({ top: 20, bottom: 20 })
        .justifyContent(FlexAlign.SpaceBetween)

        Row() {
          Text("选择展区")
            .CommonTextAttr(20, 400, "#000", 10, 1)
          Select(this.districtListOption)
            .border({
              width: 1, color: "#000000"
            })
            .enabled(this.districtList.length !== 0)
            .width(150)
            .selected(this.districtIndex)
            .value(this.districtList.length !== 0 ? this.districtText : '无可用的展区')
            .font({ size: 16, weight: 500 })
            .fontColor('#182431')
            .selectedOptionFont({ size: 16, weight: 400 })
            .optionFont({ size: 16, weight: 400 })
            .onSelect(async (index: number, text?: string | undefined) => {
              clearTimeout(TIME_TWO)
              TIME_TWO = setTimeout(async () => {
                console.info('Select:' + index)
                this.districtIndex = index;
                if (text) {
                  this.districtText = text;
                }
              }, 20)
            })
        }.width("50%")
        .margin({ top: 20, bottom: 20 })
        .justifyContent(FlexAlign.SpaceBetween)
      }.width("100%")

      Button(this.districtList.length !== 0 ? "保存并关闭" : '退出')
        .width(150)
        .onClick(async () => {
          if (this.districtList.length !== 0) {
            this.currentDistrict = {
              isAddGroup: true,
              cityId: this.cityList[this.cityIndex].id,
              cityName: this.cityList[this.cityIndex].name,
              districtName: this.districtList[this.districtIndex].name,
              districtId: this.districtList[this.districtIndex].id
            }
            this.cityArea = this.districtList[this.districtIndex].name
            console.info("zhu--districtId--" + JSON.stringify(this.currentDistrict))
            await GetCityInfo.addJoinGroup(this.districtList[this.districtIndex].id)
          }
          router.back({
            url: 'pages/Index',
            params: {
              shouldRefreshList: true
            } as ShouldRefreshList
          })
        })
    }
    .justifyContent(FlexAlign.SpaceBetween)
    .width("100%")
    .height('100%')
    .padding(30)
    .backgroundImage($r("app.media.img_bg"))
    .backgroundImageSize({
      width: "100%",
      height: "100%"
    })
  }

  aboutToDisappear() {
    clearTimeout(TIME_ONE)
    clearTimeout(TIME_TWO)
  }
}

@Extend(Text) function CommonTextAttr(fontSize: number, fontWeight: number, fontColor: string, margin?: number, opacity?: number) {
  .fontColor(fontColor)
  .fontSize(fontSize)
  .fontWeight(fontWeight)
  .margin(margin)
  .opacity(opacity)
}