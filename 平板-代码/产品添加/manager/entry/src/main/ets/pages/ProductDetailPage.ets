import SimpleTitleBar from '../component/SimpleTitleBar'
import InfoShowLayout from '../component/InfoShowLayout'
import ImageTitleLayout from '../component/ImageTitleLayout'
import BottomLayout from '../component/BottomLayout'
import HttpHelper from '../common/HttpHelper'
import Constant, { ProductInfo } from '../common/Constant'
import router from '@ohos.router'
import prompt from '@ohos.prompt'
import Log from '../util/Log'
import { ProductInfoBean } from '../bean/ProductInfoBean'
import { MessageBean } from '../bean/MessageBean'

const TAG: string = 'mw_ProductDetailPage: '

@Entry
@Component
struct ProductDetailPage {
  private productInfo: ProductInfo | undefined = undefined
  private httpHelper: HttpHelper = HttpHelper.getInstance()
  onPrintBtnClick = () => {
    this.httpHelper.doPostForReprint(this.productInfo?.barCode ?? '')
  }

  aboutToAppear() {
    this.productInfo = (router.getParams() as ProductInfoBean).productInfo
    this.httpHelper.getWorker().onmessage = message => {
      if (Constant.MSG_POST_FOR_REPRINT === message.data.msg) {
        // if (Object.is(Constant.MSG_POST_FOR_REPRINT, message.data.msg)) {
        AppStorage.SetOrCreate<boolean>('showLoadingDialog', false)
        let returnResult = message.data.result as MessageBean
        Log.info(TAG + 'main thread recv httpResult. result: ' + JSON.stringify(returnResult))
        switch (returnResult?.code ?? Constant.PRINT_RESPONSE_CODE_FAIL) {
          case Constant.PRINT_RESPONSE_CODE_FAIL:
            prompt.showToast({
              message: '标签打印失败，请稍后重试'
            })
            break
          case 0:
            break
          case Constant.PRINT_RESPONSE_CODE_SUCCESS:
            prompt.showToast({
              message: '标签打印成功'
            })
            break
          default:
            break
        }
      }
    }
  }

  build() {
    Column() {
      SimpleTitleBar({ title: '产品信息' })

      Row() {
        this.generateLeftUI()

        Divider()
          .size({ width: 1, height: '85%' })
          .backgroundColor($r('app.color.common_gray_color'))

        this.generateRightUI()
      }
      .size({ width: '100%', height: 0 })
      .alignItems(VerticalAlign.Top)
      .layoutWeight(1)
    }
    .size({ width: '100%', height: '100%' })
    .backgroundImage($r('app.media.bg_blue'))
    .backgroundImageSize(ImageSize.Cover) // 填充整个容器
    .padding(36)
  }

  @Builder
  generateLeftUI() {
    Column() {
      InfoShowLayout({
        title: '产品编号',
        detail: this.productInfo?.barCode ?? 'default',
        image: $r('app.media.close_sidebar_blue')
      })

      InfoShowLayout({
        title: '产品类型',
        detail: this.productInfo?.typeName ?? 'default',
        image: $r('app.media.more_blue')
      })

      InfoShowLayout({
        title: '产品型号',
        detail: this.productInfo?.modelName ?? 'default',
        image: $r('app.media.externaldrive_fill_blue')
      })
    }
    .size({ width: 0, height: '80%' })
    .layoutWeight(3)
  }

  @Builder
  generateRightUI() {
    Column() {
      ImageTitleLayout({ title: '产品图片', image: $r('app.media.picture_blue') })

      Row() {
        Image(this.productInfo?.image ?? $r("app.media.icon"))
          .size({ width: '90%', height: '80%' })
          .objectFit(ImageFit.Contain)
      }
      .size({ width: '90%', height: 0 })
      .layoutWeight(1)
      .justifyContent(FlexAlign.Center)
      .border({ width: 1, color: $r('app.color.common_gray_color') })

      BottomLayout({ rightBtnTxt: '重新打印标签', onPrintBtnClick: this.onPrintBtnClick })
    }
    .size({ width: 0, height: '100%' })
    .layoutWeight(4)
    .alignItems(HorizontalAlign.Start)
    .padding({ left: '5%' })
  }
}