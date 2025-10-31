import UIAbility from '@ohos.app.ability.UIAbility';
import hilog from '@ohos.hilog';
import window from '@ohos.window';
import abilityAccessCtrl, { Permissions } from '@ohos.abilityAccessCtrl';
import commonEventManager from '@ohos.commonEventManager';

const PERMISSIONS: Array<Permissions> = [
  'ohos.permission.INTERNET',
  'ohos.permission.CAMERA',
  'ohos.permission.WRITE_MEDIA',
  'ohos.permission.READ_MEDIA',
  'ohos.permission.MEDIA_LOCATION',
  "ohos.permission.GET_WIFI_LOCAL_MAC",
  "ohos.permission.GET_WIFI_INFO"
]

export default class EntryAbility extends UIAbility {
  onCreate(want, launchParam) {
    globalThis.context = this.context
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onCreate');
  }

  onDestroy() {
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onDestroy');
  }

  onWindowStageCreate(windowStage: window.WindowStage) {
    // Main window is created, set main page for this ability
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onWindowStageCreate');

    abilityAccessCtrl.createAtManager().requestPermissionsFromUser(this.context, PERMISSIONS).then(result => {
      let authResults: Array<number> = result.authResults
      authResults.forEach(authResult => {
        if (authResult !== 0) {
          //TODO 未授权处理
        }
      });

      windowStage.loadContent('pages/Index', (err, data) => {
        if (err.code) {
          hilog.error(0x0000, 'testTag', 'Failed to load the content. Cause: %{public}s', JSON.stringify(err) ?? '');
          return;
        }
        hilog.info(0x0000, 'testTag', 'Succeeded in loading the content. Data: %{public}s', JSON.stringify(data) ?? '');
      });
    }).catch(err => {

    })
  }

  onWindowStageDestroy() {
    // Main window is destroyed, release UI related resources
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onWindowStageDestroy');
  }

  onForeground() {
    commonEventManager.publish("noNotificationEvent",{code: 1,data:"open"},(err)=>{
      if(err){
        hilog.info(0x0000, 'testTag', 'noNotificationEvent open err');
      }else{
        hilog.info(0x0000, 'testTag', 'noNotificationEvent open success');
      }
    })
    // Ability has brought to foreground
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onForeground');
  }

  onBackground() {
    // Ability has back to background
    hilog.info(0x0000, 'testTag', '%{public}s', 'Ability onBackground');
  }
}
