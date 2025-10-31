export default class Constant {
    static readonly CAMERA_ID: number = 0
    static readonly PAGE_SIZE: number = 8

    static readonly RESPONSE_CODE_SUCCESS: number = 200
    static readonly PRINT_RESPONSE_CODE_FAIL: number = -1
    static readonly PRINT_RESPONSE_CODE_SUCCESS: number = 1

    static readonly MSG_GET_PRODUCT_LIST: string = 'getProductList'
    static readonly MSG_GET_PRODUCT_TYPE: string = 'getProductType'
    static readonly MSG_GET_PRODUCT_MODEL: string = 'getProductModel'
    static readonly MSG_POST_FORM: string = 'postForm'
    static readonly MSG_POST_FOR_REPRINT: string = 'postForReprint'

    //TODO修改成自己的
    static readonly BASE_URL: string = 'https://192.168.1.9:8088/'
    static readonly URL_GET_PRODUCT_LIST: string = '/hdc/api/pad/products'
    static readonly URL_GET_PRODUCT_TYPE: string = '/hdc/api/pad/findProductTypes'
    static readonly URL_GET_PRODUCT_MODEL: string = '/hdc/api/pad/findProductModels'
    static readonly URL_PRODUCT_CREATE_BASE64: string = '/hdc/api/pad/createByBase64'
    static readonly URL_PRODUCT_REPRINT: string = '/hdc/api/pad/print'
    static readonly URL = "https://191.168.1.9:8088/"
}

 class ProductInfo {
    public barCode: string = '' //条码编号
    public typeName: string = '' //类型
    public modelName: string = '' //型号
    public printState: PRINT_STATE = PRINT_STATE.DEFAULT //标签打印状态
    public image: string = ''

    constructor(barCode: string, typeName: string, modelName: string, image: string, printState: PRINT_STATE = PRINT_STATE.DEFAULT) {
        this.barCode = barCode
        this.typeName = typeName
        this.modelName = modelName
        this.image = image
        this.printState = printState
    }
}

class ProductTypeModel {
    public name: string = ''
    public code: string = ''

    constructor(name: string, code: string) {
        this.name = name
        this.code = code
    }
}

class UploadFile {
    public filename: string = ''
    public name: string = ''
    public uri: string = ''
    public type: string = ''

    constructor() {
    }
}

enum PRINT_STATE {
    DEFAULT = 1, //默认等待打印
    PRINTING, //打印中
    PRINTED, //已打印
    FAIL //打印失败
}


export { ProductInfo, ProductTypeModel, UploadFile, PRINT_STATE }
