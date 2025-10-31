import ImageTitleLayout from '../component/ImageTitleLayout'

@Component
export default struct InfoShowLayout {
  private title: string | Resource = ''
  private detail: string | Resource = ''
  private image: Resource = $r("app.media.icon")

  build() {
    Column() {
      ImageTitleLayout({ title: this.title, image: this.image })

      Row() {
        Text(this.detail)
          .fontSize($r('app.float.font_size_secondary'))
          .fontColor(Color.Black)
      }
      .size({ width: '70%', height: 56 })
      .backgroundColor($r('app.color.common_gray_color'))
      .margin({ left: 36 })
      .padding({ left: 24 })
      .border({ radius: 5 })
    }
    .alignItems(HorizontalAlign.Start)
    .size({ width: '100%', height: 0 })
    .layoutWeight(1)
  }
}