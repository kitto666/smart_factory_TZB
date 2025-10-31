@Component
export default struct ImageTitleLayout {
  private title: string | Resource = ''
  private image: Resource = $r("app.media.icon")

  build() {
    Row() {
      Image(this.image)
        .size({ width: px2vp(48), height: px2vp(48) })
        .objectFit(ImageFit.Contain)
        .margin({ right: 12 })

      Text(this.title)
        .fontSize($r('app.float.font_size_secondary'))
        .fontColor(Color.Black)
    }
    .size({ width: '100%', height: 56 })
  }
}