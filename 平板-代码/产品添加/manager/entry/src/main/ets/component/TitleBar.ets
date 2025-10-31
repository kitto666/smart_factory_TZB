import router from '@ohos.router'

@Component
export default struct TitleBar {
  private title: string | Resource = ''
  @Link currentPage: number
  @Prop totalPage: number

  build() {
    Row() {
      Row() {
        Text(this.title)
          .fontSize($r('app.float.font_size_primary'))
          .fontColor(Color.Black)
          .fontWeight(FontWeight.Bold)

        Row() {
          Image($r('app.media.btn_prev'))
            .size({ width: px2vp(48), height: px2vp(48) })
            .objectFit(ImageFit.Contain)
            .onClick(() => {
              if (this.currentPage > 1) {
                this.currentPage--
              }
            })

          Text(`${this.currentPage}/${this.totalPage}`)
            .fontSize($r('app.float.font_size_secondary'))
            .margin({ left: 12, right: 12 })

          Image($r('app.media.btn_next'))
            .size({ width: px2vp(48), height: px2vp(48) })
            .objectFit(ImageFit.Contain)
            .onClick(() => {
              if (this.currentPage < this.totalPage) {
                this.currentPage++
              }
            })
        }
        .margin({ left: 24 })
        .visibility(this.totalPage <= 1 ? Visibility.None : Visibility.Visible)
      }

      Row() {
        Image($r('app.media.ic_new'))
          .size({ width: px2vp(48), height: px2vp(48) })
          .objectFit(ImageFit.Contain)

        Text('新增产品')
          .fontColor(Color.White)
          .fontSize($r('app.float.font_size_secondary'))
          .margin({ left: 6 })
      }
      .backgroundColor($r('app.color.common_blue_color'))
      .padding(12)
      .border({ radius: 5 })
      .onClick(() => {
        router.pushUrl({
          url: 'pages/ProductAddPage'
        })
      })
    }
    .size({ width: '100%', height: 90 })
    .justifyContent(FlexAlign.SpaceBetween)
  }
}