import TitleBar from '../component/TitleBar'
import Constant, { PRINT_STATE, ProductInfo } from '../common/Constant'
import HttpHelper from '../common/HttpHelper'
import LoadingDialog from '../component/LoadingDialog'
import router from '@ohos.router'
import Log from '../util/Log'
import GetCityInfo from '../model/GetCityInfo'
import CityBean from '../bean/CityBean'
import GroupBean from '../bean/GroupBean'
import commonEventManager from '@ohos.commonEventManager'
import { MessageEvents } from '@ohos.worker'
import { MessageBean } from '../bean/MessageBean'
import { ProductsListBean } from '../bean/ProductsListBean'
import { ShouldRefreshList } from '../bean/ShouldRefreshList'
import { PrintStateInfo } from '../bean/PrintStateInfo'
import { ProductInfoBean } from '../bean/ProductInfoBean'
import wifiManager from '@ohos.wifiManager'
import http from '@ohos.net.http'

const TAG: string = 'mw_Index: '
console.info(TAG)

@Entry
@Component
struct Index {
  private tabTitles: Array<string> = ['条码编号', '类型', '型号', '更多操作', '标签信息']
  private httpHelper: HttpHelper = HttpHelper.getInstance()
  @StorageLink("cityList") cityList: CityBean[] = []
  @StorageLink("districtList") districtList: CityBean[] = []
  @StorageLink("cityArea") cityArea: string = ""
  @StorageLink("districtId") districtId: number = -1
  @State @Watch('onCurrentPageChange') currentPage: number = 1
  @StorageLink("currentDistrict") currentDistrict: GroupBean = new GroupBean()
  @State totalPage: number = 1
  @StorageLink('showLoadingDialog') @Watch('onLoadingStateChange') isLoading: boolean = false
  @State productList: Array<ProductInfo> = []
  private loadingDialog: CustomDialogController = new CustomDialogController({
    builder: LoadingDialog(),
    alignment: DialogAlignment.Center,
    customStyle: true,
    autoCancel: false,
    gridCount: 2
  })

  onLoadingStateChange() {
    Log.info(TAG + 'onLoadingStateChange called. isLoading: ' + this.isLoading)
    if (this.isLoading) {
      this.loadingDialog.open()
    } else {
      this.loadingDialog.close()
    }
  }

  onCurrentPageChange() {
    this.httpHelper.doRequestProductList(this.currentPage)
  }

  async aboutToAppear() {
    console.info(TAG + "zhu--serial--")
    this.httpHelper.doRequestProductList(this.currentPage)
    this.currentDistrict = await GetCityInfo.isAddGroupHandler() //查看是否加入了分组
    console.info("zhu--isAddGroupHandler--" + JSON.stringify(this.currentDistrict))
    if (this.currentDistrict.isAddGroup) { //加入了分组
      this.cityArea = this.currentDistrict.districtName
    } else { //未加入分组
      let cityList = await GetCityInfo.getAllCity()
      console.info("zhu--cityList--" + JSON.stringify(cityList))
      let cityId = cityList[0].id
      let districtList = await GetCityInfo.getCityDistrict(cityId)
      console.info("zhu--cityList--" + JSON.stringify(districtList))
      this.currentDistrict = {
        isAddGroup: true,
        cityId: cityId,
        cityName: cityList[0].name,
        districtId: districtList[0].id,
        districtName: districtList[0].name
      }
      this.cityArea = districtList[0].name
      console.info("zhu--currentDistrict--" + JSON.stringify(this.currentDistrict))
    }
    //this.cityArea = "苏州一区"
  }

  async onPageShow() {
    Log.info(TAG + 'onPageShow.')
    Log.info("zhu--device pad sn--" + wifiManager.getDeviceMacAddress())
    this.httpHelper.getWorker().onmessage = (message: MessageEvents) => {
      // if (Object.is(Constant.MSG_GET_PRODUCT_LIST, message.data.msg)) {
      if (Constant.MSG_GET_PRODUCT_LIST === message.data.msg) {
        AppStorage.SetOrCreate<boolean>('showLoadingDialog', false)
        console.info("zhu--message.data.data--" + JSON.stringify(message.data.result.data))
        if (message.data.result.data != undefined) {
          let returnResult = message.data.result as MessageBean
          Log.info(TAG + 'main thread recv httpResult. result: ' + JSON.stringify(returnResult))
          if (returnResult.code != -1) {
            this.totalPage = Math.ceil((returnResult?.data?.total ?? 1) / Constant.PAGE_SIZE)
            this.productList = returnResult?.data.records as ProductInfo[] ?? []
            console.info("zhu--productList--" + JSON.stringify(returnResult))
          }
        }
      }
    }
    Log.warn(TAG + 'onPageShow. shouldRefreshList: ' + (router.getParams() as ShouldRefreshList).shouldRefreshList)
    if ((router.getParams() as ShouldRefreshList).shouldRefreshList ?? false) {
      Log.info(TAG + 'back from add page. refresh product list.')
      this.httpHelper.doRequestProductList(this.currentPage)
    }
  }

  aboutToDisappear() {
    commonEventManager.publish("noNotificationEvent", { code: 2, data: "close" }, (err, data) => {
      if (err) {
        Log.info('testTag' + 'noNotificationEvent close err');
        return;
      }
      Log.info('testTag' + 'noNotificationEvent close success' + data);
    })
    Log.info(TAG + 'aboutToDisappear.')
    this.httpHelper.terminateWorker()
  }

  build() {
    Column() {
      TitleBar({
        title: '产品列表',
        currentPage: $currentPage,
        totalPage: this.totalPage
      })

      this.generateTableTitleUI()

      this.generateTableDataUI()
      Row() {
        Image($r("app.media.exhibition")).width(20).height(20)
        Text(this.cityArea)
          .CommonTextAttr(18, 400, "#d1d6da", 10, 1)
      }.position({ x: -20, y: -30 })
      // .border({width:1,color:"#ff00ff"})
      // .responseRegion({ x: "-100%", y: "-100%", width: '300%', height: '300%' })
      .width("40%")
      // .onClick(() => {
      //   router.pushUrl({
      //     url: "pages/ExhibitionCentre"
      //   })
      // })

      .gesture(
        LongPressGesture({ repeat: false, duration: 4000 })
          .onAction(() => {
            console.info("zhu--onAction LongPress")
            router.pushUrl({
              url: "pages/ExhibitionCentre"
            })
          })
      )
    }
    .size({ width: '100%', height: '100%' })
    .backgroundImage($r('app.media.bg_blue'))
    .backgroundImageSize(ImageSize.Cover) // 填充整个容器
    .padding(36)
  }

  @Builder
  generateTableTitleUI() {
    Row() {
      ForEach(this.tabTitles, (title: string, index: number) => {
        Row() {
          Text(title)
            .fontSize($r('app.float.font_size_secondary'))
            .fontColor(Color.Black)
            .fontWeight(FontWeight.Bold)
        }
        .size({ width: 0, height: '100%' })
        .layoutWeight(this.getTableTitleWeight(index))
        .backgroundColor($r('app.color.common_gray_color'))
        .margin({ left: 1, right: 1 })
        .justifyContent(FlexAlign.Center)
      }, (item: string) => item)
    }
    .size({ width: '100%', height: 56 })
    .backgroundColor(Color.White)
  }

  @Builder
  generateTableDataUI() {
    Column() {
      ForEach(this.productList, (item: ProductInfo) => {
        Row() {
          this.generateSingleItem(item.barCode, 0)

          this.generateSingleItem(item.typeName, 1)

          this.generateSingleItem(item.modelName, 2)

          Column() {
            Button('查看')
              .type(ButtonType.Normal)
              .border({ radius: 5 })
              .padding({ left: 15, top: 3, right: 15, bottom: 3 })
              .onClick(() => {
                router.pushUrl({
                  url: 'pages/ProductDetailPage',
                  params: {
                    productInfo: item
                  } as ProductInfoBean
                })
              })
          }
          .size({ width: 0, height: '100%' })
          .layoutWeight(this.getTableTitleWeight(3))
          .justifyContent(FlexAlign.Center)

          this.generateSingleItem(this.getPrintStateInfo(item.printState).text,
            4, this.getPrintStateInfo(item.printState).color)
        }
        .size({ width: '100%', height: 56 })

        Divider()
          .size({ width: '100%', height: 1 })
          .backgroundColor($r('app.color.common_gray_color'))
      }, (item: ProductInfo) => item.barCode)
    }
    .size({ width: '100%', height: 0 })
    .layoutWeight(1)
  }

  @Builder
  generateSingleItem(txt: string, index: number, color: Color | string = Color.Black) {
    Column() {
      Text(txt)
        .fontSize($r('app.float.font_size_secondary'))
        .fontColor(color)
    }
    .size({ width: 0, height: '100%' })
    .layoutWeight(this.getTableTitleWeight(index))
    .justifyContent(FlexAlign.Center)
  }

  private getTableTitleWeight(index: number) {
    return index === 2 ? 2 : 3
  }

  private getPrintStateInfo(printState: PRINT_STATE = PRINT_STATE.PRINTED): PrintStateInfo {
    let result: PrintStateInfo
    switch (printState) {
      case PRINT_STATE.DEFAULT:
        result = { text: '标签未打印', color: Color.Black }
        break
      case PRINT_STATE.PRINTING:
        result = { text: '标签打印中...', color: '#0A59F7' }
        break
      case PRINT_STATE.PRINTED:
        result = { text: '标签已打印', color: Color.Black }
        break
      case PRINT_STATE.FAIL:
        result = { text: '打印失败', color: '#FE6052' }
        break
      default:
        result = { text: '', color: Color.Black }
        break
    }
    return result
  }
}

@Extend(Text)
function CommonTextAttr(fontSize: number, fontWeight: number, fontColor: string, margin?: number, opacity?: number) {
  .fontColor(fontColor)
  .fontSize(fontSize)
  .fontWeight(fontWeight)
  .margin(margin)
  .opacity(opacity)
}