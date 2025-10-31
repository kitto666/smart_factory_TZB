export default class GroupBean {
  isAddGroup: boolean
  cityId: number
  cityName: string
  districtName: string
  districtId: number

  constructor() {
    this.isAddGroup = false
    this.cityId = -1
    this.cityName = ""
    this.districtId = -1
    this.districtName = ""
  }
}