import ImageTitleLayout from '../component/ImageTitleLayout'
import { ProductTypeModel } from '../common/Constant'

@Component
export default struct InfoSelectLayout {
  private title: string = ''
  @Link selectOptions: Array<ProductTypeModel>
  @Link selectedValue: string
  private weight: number = 1
  private image: Resource = $r("app.media.icon")

  build() {
    Column() {
      ImageTitleLayout({ title: this.title, image: this.image })

      Row() {
        Text(this.selectedValue)
          .fontSize($r('app.float.font_size_secondary'))
          .fontColor(Color.Black)

        Image($r('app.media.down_arrow_img'))
          .size({ width: 12, height: 12 })
          .objectFit(ImageFit.Contain)
      }
      .size({ width: '70%', height: 56 })
      .backgroundColor(Color.White)
      .justifyContent(FlexAlign.SpaceBetween)
      .margin({ left: 36 })
      .padding({ left: 24, right: 5 })
      .border({ radius: 5, width: 1, color: $r('app.color.common_gray_color') })
      .bindMenu(this.MyMenu())
    }
    .size({ width: '100%', height: 0 })
    .layoutWeight(this.weight)
    .alignItems(HorizontalAlign.Start)
  }

  @Builder MyMenu() {
    Menu() {
      ForEach(this.selectOptions, (item: ProductTypeModel, index: number) => {
        MenuItem({
          content: item.name
        }).onChange((isSelected: boolean) => {
          if (isSelected) {
            this.selectedValue = this.selectOptions[index].name
          }
        })
      }, (item: ProductTypeModel) => item.name)
    }
  }
}