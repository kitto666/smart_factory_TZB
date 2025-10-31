import worker from '@ohos.worker'
import Log from '../util/Log'
import Constant from '../common/Constant'
import http from '@ohos.net.http'
import deviceInfo from '@ohos.deviceInfo'
import wifiManager from '@ohos.wifiManager'
class Header {
  public contentType: string;

  constructor(contentType: string) {
    this.contentType = contentType;
  }
}
const TAG: string = 'mw_HttpWorker: '
let macs: string[] = wifiManager.getDeviceMacAddress()
let parent = worker.workerPort
parent.onmessage = message => {
  if (!Object.is(Constant.MSG_POST_FORM, message.data.msg)) {
    Log.info(TAG + 'worker thread recv msg. msg: ' + JSON.stringify(message))
  }
  // 收到主线程消息，开始后台请求
  let extraData = {}
  switch (message.data.msg) {
    case Constant.MSG_GET_PRODUCT_LIST:
      extraData = {
        'page': message.data.page,
        'size': Constant.PAGE_SIZE,
        "sn": macs
      }
      doHttpRequest(Constant.URL_GET_PRODUCT_LIST, extraData)
      break
    case Constant.MSG_POST_FOR_REPRINT:
      extraData = {
        'barCode': message.data.barCode,
        "sn": macs
      }
      doHttpRequest(Constant.URL_PRODUCT_REPRINT, extraData)
      break
    case Constant.MSG_GET_PRODUCT_TYPE:
      extraData = {
        "sn": macs
      }
      doHttpRequest(Constant.URL_GET_PRODUCT_TYPE, extraData)
      break
    case Constant.MSG_GET_PRODUCT_MODEL:
      extraData = {
        'productTypeCode': message.data.typeCode,
        "sn": macs
      }
      doHttpRequest(Constant.URL_GET_PRODUCT_MODEL, extraData)
      break
    case Constant.MSG_POST_FORM:
      extraData = {
        'fileName': message.data.fileName,
        'modelCode': message.data.modelCode,
        'base64': message.data.base64.split(',')[1], //去除data:image/jpg;base64前缀
        "sn": macs
      }
      Log.info(TAG + 'fileName' + Constant.URL_PRODUCT_CREATE_BASE64 + ' fileName: '
        + message.data.fileName + ' modelCode: ' + message.data.modelCode)
      Log.info("zhu--message--" + JSON.stringify(extraData))
    // @ts-ignore
      Log.info("zhu--message222--" + JSON.stringify(extraData.base64))
      doHttpRequest(Constant.URL_PRODUCT_CREATE_BASE64, extraData)
      break
    default:
      break
  }
}

async function doHttpRequest(url: string, extraData: object) {
  if (!Object.is(Constant.URL_PRODUCT_CREATE_BASE64, url)) {
    Log.info(TAG + 'doHttpRequest url: ' + url + ' extraData: ' + JSON.stringify(extraData))
  }
  let httpRequest = http.createHttp()
  httpRequest.request(
    Constant.BASE_URL + url,
    {
      method: http.RequestMethod.POST,
      extraData: extraData,
      connectTimeout: 30 * 1000,
      readTimeout: 30 * 1000,
      header: new Header('application/json'),
    },
    (err, data) => {
      if (err) {
        Log.error(TAG + 'doHttpRequest error. url: ' + url + ' errInfo: ' + JSON.stringify(err))
        onHttpRequestDataReceive(url)
      } else {
        if (Object.is(data.responseCode, Constant.RESPONSE_CODE_SUCCESS)) {
          Log.info(TAG + 'doHttpRequest success. result: ' + JSON.stringify(data.result))
          Log.info(TAG + 'doHttpRequest success. result: url ' + url)
          onHttpRequestDataReceive(url, JSON.parse(data.result.toString()))
        } else {
          Log.error(TAG + 'doHttpRequest failed. responseCode: ' + data.responseCode)
          onHttpRequestDataReceive(url)
        }
      }
      httpRequest.destroy()
    }
  )
}

function onHttpRequestDataReceive(requestUrl: string, result?: any) {
  Log.info(TAG + 'onHttpRequestDataReceive. requestUrl: ' + requestUrl)
  let backMsg: string = ''
  switch (requestUrl) {
    case Constant.URL_GET_PRODUCT_LIST:
      backMsg = Constant.MSG_GET_PRODUCT_LIST
      break
    case Constant.URL_GET_PRODUCT_TYPE:
      backMsg = Constant.MSG_GET_PRODUCT_TYPE
      break
    case Constant.URL_GET_PRODUCT_MODEL:
      backMsg = Constant.MSG_GET_PRODUCT_MODEL
      break
    case Constant.URL_PRODUCT_REPRINT:
      backMsg = Constant.MSG_POST_FOR_REPRINT
      break
    case Constant.URL_PRODUCT_CREATE_BASE64:
      backMsg = Constant.MSG_POST_FORM
      break
    default:
      break
  }
  parent.postMessage({
    msg: backMsg,
    result: result ?? '{"": ""}'
  })
}

// request上传接口暂不支持https
/*async function doPostForm(context: common.BaseContext, url: string, data: Array<request.RequestData>, file: UploadFile) {
    Log.info(TAG + 'doPostForm. url: ' + url + ' data: ' + JSON.stringify(data) + ' uploadFile: ' + JSON.stringify(file))
    let uploadConfig = {
        url: Constant.BASE_URL + url,
        header: { key1: 'Content-Type', key2: 'multipart/form-data' },
        method: 'POST',
        files: [{ filename: file.filename, name: file.name, uri: file.uri, type: file.type }],
        data: data
    }
    try {
        request.uploadFile(context, uploadConfig).then((uploadTask) => {

            uploadTask.on('progress', (uploadedSize, totalSize) => {
                Log.info(TAG + 'doPostForm progress. uploadedSize: ' + uploadedSize + ' totalSize: ' + totalSize)
            })

            uploadTask.on('headerReceive', headers => {
                Log.info(TAG + 'doPostForm headers: ' + JSON.stringify(headers))
            })

            uploadTask.on('complete', taskStates => {
                Log.info(TAG + 'doPostForm complete. taskStateSize: ' + taskStates.length)
                processUploadImgFail(true)
            })

            uploadTask.on('fail', taskStates => {
                Log.info(TAG + 'doPostForm fail. taskState: ' + JSON.stringify(taskStates[0]) + ' size: ' + taskStates.length)
                processUploadImgFail(false)
            })
        }).catch((err) => {
            Log.error(TAG + 'doPostForm err. err: ' + JSON.stringify(err))
            processUploadImgFail(false)
        })
    } catch (err) {
        Log.error(TAG + 'doPostForm err. err(1): ' + JSON.stringify(err))
        processUploadImgFail(false)
    }
}

function processUploadImgFail(result: boolean) {
    parent.postMessage({
        msg: Constant.MSG_POST_FORM,
        result: result,
    })
}*/