<template>
  <div id="app">
    <router-view />
  </div>
</template>

<script>
import Local from '@/store/localSave.js'
export default {
  data() {
    return {
      token: '',
    };
  },
  onLoad() {},
  created: function() {
    // 修改默认跳转路径为 /home
    this.$router.push({
      path: '/home',
    });
  },

  methods: {}
};
</script>

<style>
#app {
  font-family: 'Avenir', Helvetica, Arial, sans-serif;
  -webkit-font-smoothing: antialiased;
  -moz-osx-font-smoothing: grayscale;
  text-align: center;
  color: white;
  height: 100vh;
  width: 100vw;
  background-color: white;
}

* {
  margin: 0;
  padding: 0;
  box-sizing: border-box;
}

body {
  overflow: hidden;
}
</style>