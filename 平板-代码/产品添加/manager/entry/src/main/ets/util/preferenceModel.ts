import dataPreferences from '@ohos.data.preferences';
let preference: dataPreferences.Preferences;
class preferenceModel {
  async getPreferencesFromStorage() {
    preference = await dataPreferences.getPreferences(globalThis.context, "mystore")
  }

  async putPreference<T>(key: string, value: T) {
    try {
      if (!preference) {
        await this.getPreferencesFromStorage();
      }
      await preference.put(key, JSON.stringify(value))
      await preference.flush();
    } catch (e) {
      console.info("zhu--flush--" + JSON.stringify(e))
    }
  }

  async getPreference<T>(key: string): Promise<T> {
    let fruit: string = ""
    if (!preference) {
      await this.getPreferencesFromStorage();
    }
    fruit = await preference.get(key, "") as string
    console.info("zhu--fruit--" + JSON.stringify(fruit))
    return JSON.parse(fruit)
  }

  async hasPreference(key: string): Promise<boolean> {
    try {
      if (!preference) {
        await this.getPreferencesFromStorage();
      }
      let flag = await preference.has(key)
      return flag
    } catch (e) {
      console.info("zhu--preference--" + JSON.stringify(e.message))
    }
  }

  async deletePreference<T>(key: string): Promise<void> {
    if (!preference) {
      await this.getPreferencesFromStorage();
    }
    await preference.delete(key)
  }
}

export default new preferenceModel();