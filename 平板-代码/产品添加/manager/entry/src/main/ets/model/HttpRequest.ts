import http from '@ohos.net.http';
import promptAction from '@ohos.promptAction';
import Constant from '../common/Constant';

class HttpRequest {
  prefixUrl: string = Constant.URL
  async request(url: string, options: http.HttpRequestOptions) {
    try {
      console.info("zhu---url---" + this.prefixUrl + url)
      console.info("zhu---options---" + JSON.stringify(options))
      let httpRequest = http.createHttp();
      let res = await httpRequest.request(this.prefixUrl + url, options)
      console.info("zhu--res--" + JSON.stringify(res))
      return {
        code: res.responseCode,
        result: JSON.parse(res.result.toString())
      }
      // httpRequest.off('headersReceive');
      // httpRequest.destroy();
    } catch (e) {
      console.info("zhu--http err-->" + JSON.stringify(e))
      promptAction.showToast({
        message: '获取数据失败',
        duration: 2000
      });
    }
  }
}

export default new HttpRequest()