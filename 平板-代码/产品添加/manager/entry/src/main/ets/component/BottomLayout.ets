import router from '@ohos.router'

@Component
export default struct BottomLayout {
  private rightBtnTxt: string | Resource = ''
  private onPrintBtnClick: () => void = () => {}

  build() {
    Row() {
      Row() {
        Text('返回')
          .fontSize($r('app.float.font_size_secondary'))
          .fontColor(Color.Black)
      }
      .size({ width: 0, height: '100%' })
      .layoutWeight(1)
      .backgroundColor(Color.White)
      .border({ width: 1, radius: 8 ,color: $r('app.color.common_gray_color')})
      .margin({ right: 24 })
      .justifyContent(FlexAlign.Center)
      .onClick(() => {
        router.back()
        // router.pushUrl({
        //   url:"pages/Index"
        // })
      })

      Row() {
        Image($r('app.media.ic_print'))
          .size({ width: px2vp(48), height: px2vp(48) })
          .objectFit(ImageFit.Contain)
          .margin({ right: 12 })

        Text(this.rightBtnTxt)
          .fontSize($r('app.float.font_size_secondary'))
          .fontColor(Color.White)
      }
      .size({ width: 0, height: '100%' })
      .backgroundColor('#0A59F7')
      .layoutWeight(3)
      .justifyContent(FlexAlign.Center)
      .border({ radius: 8 })
      .onClick(() => {
        this.onPrintBtnClick()
      })
    }
    .size({ width: '90%', height: 56 })
    .margin({ top: 32 })
  }
}