@Component
export default struct SimpleTitleBar {
  private title: string | Resource = ''

  build() {
    Row() {
      Text(this.title)
        .fontSize($r('app.float.font_size_primary'))
        .fontColor(Color.Black)
        .fontWeight(FontWeight.Bold)
    }
    .size({ width: '100%', height: 90 })
    .justifyContent(FlexAlign.SpaceBetween)
  }
}