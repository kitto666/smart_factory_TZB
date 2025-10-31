import worker from '@ohos.worker'
import Constant from '../common/Constant'

const TAG: string = 'mw_HttpHelper: '

export default class HttpHelper {
  private mWorker = new worker.ThreadWorker('entry/ets/common/HttpWorker.ts')
  private static INSTANCE: HttpHelper = new HttpHelper()

  private constructor() {

  }

  public static getInstance(): HttpHelper {
    return this.INSTANCE;
  }

  /**
   * 请求产品列表
   * @param currentPage
   */
  public doRequestProductList(currentPage: number) {
    AppStorage.SetOrCreate<boolean>('showLoadingDialog', true)
    this.mWorker.postMessage({
      msg: Constant.MSG_GET_PRODUCT_LIST,
      page: currentPage
    })
  }

  /**
   * 请求产品类型
   */
  public doRequestProductType() {
    AppStorage.SetOrCreate<boolean>('showLoadingDialog', true)
    this.mWorker.postMessage({
      msg: Constant.MSG_GET_PRODUCT_TYPE
    })
  }

  /**
   * 请求产品型号
   */
  public doRequestProductModel(productTypeCode?: string) {
    this.mWorker.postMessage({
      msg: Constant.MSG_GET_PRODUCT_MODEL,
      typeCode: productTypeCode
    })
  }

  /**
   * 提交新增产品
   * @param base64 图片转base64
   * @param fileName
   * @param modelCode
   */
  public doPostForm(base64: string, fileName: string, modelCode?: string) {
    AppStorage.SetOrCreate<boolean>('showLoadingDialog', true)
    this.mWorker.postMessage({
      msg: Constant.MSG_POST_FORM,
      base64: base64,
      fileName: fileName,
      modelCode: modelCode
    })
  }

  /**
   * 提交重新打印标签请求
   * @param productNo
   */
  public doPostForReprint(barCode: string) {
    AppStorage.SetOrCreate<boolean>('showLoadingDialog', true)
    this.mWorker.postMessage({
      msg: Constant.MSG_POST_FOR_REPRINT,
      barCode: barCode
    })
  }

  public getWorker() {
    return this.mWorker
  }

  public terminateWorker(): void {
    this.mWorker.terminate()
  }
}