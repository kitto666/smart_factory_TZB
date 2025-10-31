import CameraHelper from '../common/CameraHelper'
import router from '@ohos.router'
import Log from '../util/Log'

const TAG: string = 'mw_CapturePage: '

@Entry
@Component
struct CapturePage {
  private mXComponentController: XComponentController = new XComponentController()
  private mSurfaceId: string = ''
  private cameraHelper: CameraHelper = new CameraHelper(getContext(this))
  @State capturedImgPath: string = ''
  @State isCaptureState: boolean = true
  @StorageLink("isXComponent") isXComponent: boolean = true

   handleTakePicture = (imgPath: string)=> {
    this.isCaptureState = false
    this.capturedImgPath = imgPath
    this.cameraHelper.releaseCamera()
  }

  aboutToAppear() {
    Log.info(TAG + 'aboutToAppear.')
    this.cameraHelper.setTakePictureCallback(this.handleTakePicture)
  }
  onPageShow(){
    this.isXComponent = true
  }
  aboutToDisappear() {
    Log.info(TAG + 'aboutToDisappear.')
    this.cameraHelper.releaseCamera()
  }

  build() {

    Stack() {
      this.generatePreviewUI()

      this.generatePhotoUI()
    }
  }

  @Builder generatePreviewUI() {
    Column() {
      XComponent({
        id: 'captureComponent',
        type: 'surface',
        controller: this.mXComponentController })
        .onLoad(() => {
          this.mSurfaceId = this.mXComponentController.getXComponentSurfaceId()

          this.cameraHelper.createCamera(this.mSurfaceId)
        })
        .visibility(this.isXComponent ? Visibility.Visible : Visibility.None)
          // .size({ width: '100%', height: 0 })
        .size({ width: 640 * 1.6, height: '100%' })
      // .layoutWeight(1)

      Column() {
        Text('轻触拍照')
          .fontColor(Color.White)
          .fontSize(18)
          .margin({ bottom: 20 })

        Image($r('app.media.take_photo_normal'))
          .size({ width: 70, height: 70 })
          .onClick(async () => {
            await this.cameraHelper.takePicture()
            this.isXComponent = false
          })
      }
      .size({ height: 140, width: '100%' })
      .padding({ bottom: 10 })
      // .backgroundColor(Color.Black)
      .justifyContent(FlexAlign.Center)
      .markAnchor({
        x: "50%", y: "50%"
      })
      .position({
        x: "50%", y: "90%"
      })
    }
    .backgroundColor(Color.Black)
    .size({ width: '100%', height: '100%' })
    .visibility(this.isCaptureState ? Visibility.Visible : Visibility.None)
  }

  @Builder generatePhotoUI() {
    Stack() {
      Image(`file:///${this.capturedImgPath}`)
        .size({ width: '100%', height: '100%' })
        .objectFit(ImageFit.Contain)

      Row() {
        Button('重新拍照')
          .type(ButtonType.Normal)
          .width('10%')
          .onClick(() => {
            this.cameraHelper.delImgFromSandBox(this.capturedImgPath)
            this.cameraHelper.createCamera(this.mSurfaceId).then(() => {
              this.isCaptureState = true
              let timer = setTimeout(() => {
                this.isXComponent = true
                clearTimeout(timer)
              }, 500)
            })
          })

        Button('确定')
          .type(ButtonType.Normal)
          .width('10%')
          .onClick(() => {
            AppStorage.SetOrCreate<string>('capturedImgSrc', this.capturedImgPath)
            router.back()
          })
      }
      .size({ width: '90%', height: 88 })
      .justifyContent(FlexAlign.SpaceBetween)
    }
    .size({ width: '100%', height: '100%' })
    .backgroundColor("#000000")
    .alignContent(Alignment.Bottom)
    .visibility(this.isCaptureState ? Visibility.None : Visibility.Visible)
  }
}