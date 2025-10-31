@CustomDialog
export default struct LoadingDialog {
  private controller: CustomDialogController

  build() {
    Column() {
      LoadingProgress()
        .color(Color.Gray)
        .width(100)
        .height(100)
    }
  }
}