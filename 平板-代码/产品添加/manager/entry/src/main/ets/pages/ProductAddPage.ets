import SimpleTitleBar from '../component/SimpleTitleBar'
import ImageTitleLayout from '../component/ImageTitleLayout'
import BottomLayout from '../component/BottomLayout'
import InfoSelectLayout from '../component/InfoSelectLayout'
import HttpHelper from '../common/HttpHelper'
import Constant, { ProductTypeModel } from '../common/Constant'
import router from '@ohos.router'
import prompt from '@ohos.prompt'
import Log from '../util/Log'
import { ShouldRefreshList } from '../bean/ShouldRefreshList'
import { MessageBean } from '../bean/MessageBean'

const TAG: string = 'mw_ProductAddPage: '

@Entry
@Component
struct ProductAddPage {
  @State @Watch('onProductTypeSelectValueChange') productTypeSelectValue: string = '选择产品类型'
  @State productModelSelectValue: string = '选择产品型号'
  @State productTypesList: Array<ProductTypeModel> = []
  @State productModelsList: Array<ProductTypeModel> = []
  @StorageLink('capturedImgSrc') @Watch('onCapturedImgChanged') localImgSrc: string = ''
  private httpHelper: HttpHelper = HttpHelper.getInstance()
  private canvasSettings: RenderingContextSettings = new RenderingContextSettings(true)
  private canvasContext: CanvasRenderingContext2D = new CanvasRenderingContext2D(this.canvasSettings)
  private imageBitmap: ImageBitmap | undefined = undefined
  @State resultBase64: string = ''

  onProductTypeSelectValueChange() {
    this.httpHelper.doRequestProductModel(this.productTypesList.find((item: ProductTypeModel) => {
      // return Object.is(item.name, this.productTypeSelectValue)
      return item.name === this.productTypeSelectValue
    })?.code)
  }

  onCapturedImgChanged() {
    Log.info(TAG + 'onCapturedImgChanged. localImgSrc: ' + this.localImgSrc)
    this.imageBitmap = new ImageBitmap(`file://${this.localImgSrc}`)
    Log.info(TAG + 'onReady called. imgWidth: ' + this.imageBitmap.width + ' height: ' + this.imageBitmap.height +
      ' canvasWidth: ' + this.canvasContext.width + ' canvasHeight: ' + this.canvasContext.height)

    //this.canvasContext.width / 8
    this.canvasContext.drawImage(this.imageBitmap, 0, 0,
      this.canvasContext.width * 0.5, this.canvasContext.height * 0.5)
    this.resultBase64 = this.canvasContext.toDataURL('image/png', 1)
    Log.info(TAG + 'canvas. base64Len: ' + this.resultBase64.length)
  }

  private onPrintBtnClick = () => {
    if (this.productTypeSelectValue === '选择产品类型') {
      // if (Object.is(this.productTypeSelectValue, '选择产品类型')) {
      this.showToast('请选择产品类型')
      return
      // } else if (Object.is(this.productModelSelectValue, '选择产品型号')) {
    } else if (this.productModelSelectValue === '选择产品型号') {
      this.showToast('请选择产品型号')
      return
    } else if (!this.isCapturedLocalImgValid()) {
      this.showToast('请选择产品图片')
      return
    }
    this.httpHelper.doPostForm(this.resultBase64, this.localImgSrc.split('cache/')[1], this.productModelsList?.find((item: ProductTypeModel) => {
      // return Object.is(item.name, this.productModelSelectValue)
      return item.name === this.productModelSelectValue
    })?.code ?? '-1')
  }

  aboutToAppear() {
    Log.info(TAG + 'aboutToAppear')

    this.localImgSrc = ''
    this.httpHelper.getWorker().onmessage = message => {
      AppStorage.SetOrCreate<boolean>('showLoadingDialog', false)
      let returnResult = message.data.result as MessageBean
      Log.info(TAG + 'main thread recv httpResult. result: ' + JSON.stringify(returnResult))
      switch (message.data.msg) {
        case Constant.MSG_GET_PRODUCT_TYPE:
          this.productTypesList = returnResult?.data?.list as ProductTypeModel[] ?? [] as ProductTypeModel[]
          this.productModelSelectValue = '选择产品型号'
          break
        case Constant.MSG_GET_PRODUCT_MODEL:
          this.productModelsList = returnResult?.data?.list as ProductTypeModel[] ?? [] as ProductTypeModel[]
          break
        case Constant.MSG_POST_FORM:
          console.info("zhu--returnResult--" + JSON.stringify(returnResult))
          switch (returnResult?.code ?? Constant.PRINT_RESPONSE_CODE_FAIL) {
            case Constant.PRINT_RESPONSE_CODE_FAIL:
              this.showToast('产品提交失败，请稍后重试')
              break
            case 0:
              this.showToast('标签打印完成')
              router.back({
                url: 'pages/Index',
                params: {
                  shouldRefreshList: true
                } as ShouldRefreshList
              })
              break
            case Constant.PRINT_RESPONSE_CODE_SUCCESS:
              this.showToast('提交成功')
              router.back({
                url: 'pages/Index',
                params: {
                  shouldRefreshList: true
                } as ShouldRefreshList
              })
              break
            default:
              break
          }
        default:
          break
      }
    }

    this.httpHelper.doRequestProductType()
  }

  build() {
    Column() {
      SimpleTitleBar({ title: '新增产品' })

      Row() {
        this.generateLeftUI()

        Divider()
          .size({ width: 1, height: '80%' })
          .backgroundColor($r('app.color.common_gray_color'))

        this.generateRightUI()
      }
      .size({ width: '100%', height: 0 })
      .alignItems(VerticalAlign.Center)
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
      InfoSelectLayout({
        title: '产品类型',
        selectedValue: $productTypeSelectValue,
        selectOptions: $productTypesList,
        image: $r('app.media.externaldrive_fill_blue')
      })

      InfoSelectLayout({
        title: '产品型号',
        selectedValue: $productModelSelectValue,
        selectOptions: $productModelsList,
        image: $r('app.media.more_blue'),
        weight: 2
      })
    }
    .size({ width: 0, height: '80%' })
    .layoutWeight(3)
  }

  @Builder
  generateRightUI() {
    Column() {
      ImageTitleLayout({ title: '产品图片', image: $r('app.media.picture_blue') })

      Stack() {
        Column() {
          Image($r('app.media.camera_blue'))
            .size({ width: px2vp(80), height: px2vp(73) })
            .objectFit(ImageFit.Contain)

          Text('点击拍照')
            .fontSize('20fp')
            .margin({ top: 24 })
        }
        .size({ width: '100%', height: '100%' })
        .justifyContent(FlexAlign.Center)
        .backgroundColor($r('app.color.common_gray_color'))
        .visibility(this.isCapturedLocalImgValid() ? Visibility.None : Visibility.Visible)
        .onClick(() => {
          router.pushUrl({
            url: 'pages/CapturePage'
          })
        })

        Column() {
          Canvas(this.canvasContext)
            .size({ width: '95%', height: '95%' })
            .onReady(() => {
              Log.info(TAG + 'onReady called.')
            })
            .onAreaChange(() => {
              Log.info(TAG + 'onAreaChange called.')
            })
          // .visibility(Visibility.None)
          // Image('file://'+this.localImgSrc)
          //   .size({ width: '95%', height: '95%' })
        }
        .visibility(this.isCapturedLocalImgValid() ? Visibility.Visible : Visibility.None)
        .size({ width: '100%', height: '100%' })
        .justifyContent(FlexAlign.Center)
      }
      .size({ width: '90%', height: 0 })
      .layoutWeight(1)
      .border({ width: 1 })

      BottomLayout({ rightBtnTxt: '提交并打印标签', onPrintBtnClick: this.onPrintBtnClick })
    }
    .size({ width: 0, height: '100%' })
    .layoutWeight(4)
    .alignItems(HorizontalAlign.Start)
    .padding({ left: '5%' })
  }

  private isCapturedLocalImgValid(): boolean {
    // if (this.localImgSrc && !Object.is(this.localImgSrc, '')) {
    if (this.localImgSrc && this.localImgSrc != '') {
      return true
    }
    return false
  }

  private showToast(msg: string, duration: number = 1500) {
    prompt.showToast({
      message: msg,
      duration: duration
    })
  }
}